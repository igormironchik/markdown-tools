/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollector.h"
#include "../settings.h"
#include "block.h"
#include "blockquote.h"
#include "blockspane.h"
#include "code.h"
#include "emoji.h"
#include "footnote.h"
#include "footnoteref.h"
#include "footnotesline.h"
#include "heading.h"
#include "horizontalline.h"
#include "image.h"
#include "inlinecode.h"
#include "link.h"
#include "linkref.h"
#include "list.h"
#include "listitem.h"
#include "math.h"
#include "paragraph.h"
#include "rawhtml.h"
#include "table.h"
#include "tablecell.h"
#include "text.h"
#include "yaml.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/emoji_parser.h>

// Qt include.
#include <QApplication>
#include <QElapsedTimer>
#include <QScopedValueRollback>

namespace MdEditor
{

struct Animator {
    Animator()
    {
        m_t.start();
    }

    static Animator &animator()
    {
        static Animator a;
        return a;
    }

    void process()
    {
        if (m_t.hasExpired(1)) {
            QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
            m_t.restart();
        }
    }

    QElapsedTimer m_t;
};

template<class T, class I>
struct Appender {
    Appender(const Settings &s,
             BlocksPane *pane,
             QStack<Block *> &stack,
             I *i,
             QHash<MD::Item *,
                   Block *> *hash,
             QThread *thread,
             const EditorStuff &editor,
             QSharedPointer<MD::Document> doc,
             qsizetype &idx)
        : m_stack(stack)
    {
        Animator::animator().process();

        auto parent = m_stack.isEmpty() ? pane : m_stack.top();
        const auto useIdx = m_stack.size() == 1;

        m_stack.push(new T(s, i, thread, editor, parent, doc, parent, pane));

        if (!useIdx) {
            parent->appendBlock(m_stack.top());
        } else {
            if (idx == -1) {
                parent->appendBlock(m_stack.top());
            } else {
                parent->insertBlockAt(idx++, m_stack.top());
            }
        }

        m_stack.top()->show();

        hash->insert(i, m_stack.top());
    }

    Appender(const Settings &s,
             BlocksPane *pane,
             QStack<Block *> &stack,
             I *i,
             QHash<MD::Item *,
                   Block *> *hash,
             QThread *thread,
             const EditorStuff &editor,
             bool useHandle,
             QSharedPointer<MD::Document> doc,
             qsizetype &idx)
        : m_stack(stack)
    {
        Animator::animator().process();

        auto parent = m_stack.isEmpty() ? pane : m_stack.top();
        const auto useIdx = m_stack.size() == 1;

        m_stack.push(new T(s, i, thread, useHandle, editor, parent, doc, parent, pane));

        if (!useIdx) {
            parent->appendBlock(m_stack.top());
        } else {
            if (idx == -1) {
                parent->appendBlock(m_stack.top());
            } else {
                parent->insertBlockAt(idx++, m_stack.top());
            }
        }

        m_stack.top()->show();

        hash->insert(i, m_stack.top());
    }

    ~Appender()
    {
        m_stack.pop();
    }

    QStack<Block *> &m_stack;
};

template<class T, class I>
struct InlineAppender {
    InlineAppender(const Settings &s,
                   QStack<Block *> &stack,
                   I *i,
                   MD::Link *currentLink,
                   QThread *thread)
    {
        Animator::animator().process();

        auto parent = static_cast<Paragraph *>(stack.top());

        parent->addBlock(QSharedPointer<T>::create(s, i, currentLink, thread, parent));
    }
};

BlocksCollector::BlocksCollector() = default;
BlocksCollector::~BlocksCollector() = default;

void BlocksCollector::collect(QHash<MD::Item *,
                                    Block *> &hash,
                              const Settings &settings,
                              QSharedPointer<MD::Document> doc,
                              BlocksPane *pane,
                              Block *parent,
                              QThread *workingThread,
                              const EditorStuff &editor,
                              QSharedPointer<MD::Document> collectFrom,
                              qsizetype idx,
                              const QString &wd)
{
    m_pane = pane;
    m_workingThread = workingThread;
    m_doc = doc;
    m_settings = &settings;
    m_editor = &editor;
    m_hash = &hash;
    m_stack.push(parent);
    m_idx = idx;
    m_wd = wd;

    MD::Visitor::process(collectFrom);

    processFootnotes();

    processRefs(collectFrom, wd, true);
}

void BlocksCollector::collect(const Settings &settings,
                              TableCell *parent,
                              MD::Paragraph *p,
                              QThread *workingThread,
                              const QString &wd)
{
    m_pane = nullptr;
    m_workingThread = workingThread;
    m_settings = &settings;
    m_editor = nullptr;
    m_hash = nullptr;
    m_stack.push(parent);
    m_skipTopLevel = true;
    m_wd = wd;

    onParagraph(p, false, false);
}

void BlocksCollector::collect(const Settings &settings,
                              TableCell *parent,
                              MD::TableCell *c,
                              QThread *workingThread,
                              const QString &wd)
{
    m_pane = nullptr;
    m_workingThread = workingThread;
    m_settings = &settings;
    m_editor = nullptr;
    m_hash = nullptr;
    m_stack.push(parent);
    m_skipTopLevel = true;
    m_wd = wd;

    QScopedValueRollback v(m_inTableCell, true);

    onTableCell(c);
}

void BlocksCollector::processFootnotes()
{
    if (!m_fns.isEmpty()) {
        if (m_pane->footnotesCount() == 0) {
            m_pane->appendBlock(
                new FootnotesLine(*m_settings, m_workingThread, false, *m_editor, m_pane, m_doc, m_pane, m_pane));
        }

        int i = m_pane->footnotesCount() + 1;

        for (auto it = m_fns.cbegin(), last = m_fns.cend(); it != last; ++it) {
            m_stack.push(new Footnote(*m_settings,
                                      i++,
                                      m_fns.size(),
                                      *it,
                                      m_workingThread,
                                      *m_editor,
                                      m_pane,
                                      m_doc,
                                      m_pane,
                                      m_pane));

            m_hash->insert(*it, m_stack.top());

            m_pane->appendFootnote(m_stack.top());

            onFootnote(*it);

            m_stack.pop();
        }

        m_fns.clear();
    }
}

void BlocksCollector::processRefs(QSharedPointer<MD::Document> doc,
                                  const QString &wd,
                                  bool excludeDupl)
{
    if (!doc->labeledLinks().isEmpty()) {
        QSet<QString> ids;

        if (m_pane->linkRefsCount() == 0) {
            m_pane->appendBlock(
                new FootnotesLine(*m_settings, m_workingThread, false, *m_editor, m_pane, m_doc, m_pane, m_pane));
        }

        for (auto it = doc->labeledLinks().cbegin(), last = doc->labeledLinks().cend(); it != last; ++it) {
            if (!ids.contains(it.key())) {
                ids.insert(it.key());

                auto lit = m_doc->labeledLinks().find(it.key());

                if (excludeDupl && lit != m_doc->labeledLinks().cend()) {
                    continue;
                }

                if (lit == m_doc->labeledLinks().cend()) {
                    m_doc->insertLabeledLink(it.key(), it.value());
                }

                auto ref = new LinkRef(wd,
                                       *m_settings,
                                       it.value().get(),
                                       m_workingThread,
                                       *m_editor,
                                       m_pane,
                                       m_doc,
                                       m_pane,
                                       m_pane);

                m_hash->insert(it.value().get(), ref);

                m_pane->appendLinkRef(ref);
            }
        }
    }
}

void BlocksCollector::collect(QHash<MD::Item *,
                                    Block *> &hash,
                              const Settings &settings,
                              QSharedPointer<MD::Document> doc,
                              BlocksPane *pane,
                              QThread *workingThread,
                              const EditorStuff &editor,
                              const QString &wd)
{
    m_pane = pane;
    m_workingThread = workingThread;
    m_doc = doc;
    m_settings = &settings;
    m_editor = &editor;
    m_hash = &hash;
    m_hash->clear();
    m_wd = wd;

    MD::Visitor::process(m_doc);

    processFootnotes();

    processRefs(m_doc, wd, false);
}

void BlocksCollector::collect(QHash<MD::Item *,
                                    Block *> &hash,
                              const Settings &settings,
                              MD::Block *block,
                              Block *collection,
                              QThread *workingThread,
                              bool skipTopLevel,
                              bool useHandle,
                              const EditorStuff &editor,
                              QSharedPointer<MD::Document> doc,
                              const QString &wd)
{
    m_settings = &settings;
    m_doc = doc;
    m_editor = &editor;
    m_pane = nullptr;
    m_workingThread = workingThread;
    m_stack.push(collection);
    m_hash = &hash;
    m_hash->clear();
    m_skipTopLevel = skipTopLevel;
    m_useHandle = useHandle;
    m_wd = wd;

    if (static_cast<int>(block->type()) >= static_cast<int>(MD::ItemType::UserDefined)) {
        onUserDefined(block);
    } else {
        switch (block->type()) {
        case MD::ItemType::Paragraph:
            onParagraph(static_cast<MD::Paragraph *>(block), true);
            break;

        case MD::ItemType::Blockquote:
            onBlockquote(static_cast<MD::Blockquote *>(block));
            break;

        case MD::ItemType::List:
            onList(static_cast<MD::List *>(block));
            break;

        default:
            break;
        }
    }

    m_stack.pop();
}

void BlocksCollector::onAddLineEnding()
{
}

void BlocksCollector::onUserDefined(MD::Item *i)
{
    if (i->type() == MdPdf::EmojiItem::emojiType()) {
        auto e = static_cast<MdPdf::EmojiItem *>(i);

        InlineAppender<Emoji, MdPdf::EmojiItem> a(*m_settings, m_stack, e, m_currentLink, m_workingThread);

        m_lastLine = e->endLine();
    }
}

void BlocksCollector::onText(MD::Text *t)
{
    if (t->text()[0] == MD::s_spaceChar || m_lastLine != t->startLine()) {
        auto &children = m_stack.top()->childrenBlocks();
        if (Text *tmp = children.isEmpty() ? nullptr : dynamic_cast<Text *>(children.back()); tmp != nullptr) {
            tmp->appendSpace();
        } else {
            static_cast<Paragraph *>(m_stack.top())
                ->addBlock(QSharedPointer<Text>::create(*m_settings,
                                                        QString(1, MD::s_spaceChar),
                                                        t,
                                                        m_currentLink,
                                                        m_workingThread,
                                                        m_stack.top()));
        }
    }

    m_lastLine = t->startLine();

    const auto words = t->text().split(MD::s_spaceChar, Qt::SkipEmptyParts);

    bool first = true;

    for (const auto &w : words) {
        Animator::animator().process();

        if (!first) {
            auto p = static_cast<Paragraph *>(m_stack.top());
            static_cast<Text *>(p->blockAt(p->count() - 1))->appendSpace();
        }

        first = false;

        static_cast<Paragraph *>(m_stack.top())
            ->addBlock(QSharedPointer<Text>::create(*m_settings, w, t, m_currentLink, m_workingThread, m_stack.top()));
    }

    if (t->text().length() > 1 && t->text()[t->text().length() - 1] == MD::s_spaceChar) {
        auto p = static_cast<Paragraph *>(m_stack.top());
        static_cast<Text *>(p->blockAt(p->count() - 1))->appendSpace();
    }
}

void BlocksCollector::onMath(MD::Math *m)
{
    InlineAppender<Math, MD::Math> a(*m_settings, m_stack, m, m_currentLink, m_workingThread);

    m_lastLine = m->endLine();
}

void BlocksCollector::onLineBreak(MD::LineBreak *b)
{
}

void BlocksCollector::onParagraph(MD::Paragraph *p,
                                  bool wrap,
                                  bool skipOpeningWrap)
{
    QScopedValueRollback v(m_inParagraph, true);

    auto process = [&]() {
        QScopedValueRollback s(m_skipTopLevel, false);

        m_lastLine = p->startLine();

        MD::Visitor::onParagraph(p, wrap, skipOpeningWrap);
    };

    if (!m_skipTopLevel) {
        Appender<Paragraph, MD::Paragraph>
            a(*m_settings, m_pane, m_stack, p, m_hash, m_workingThread, *m_editor, m_useHandle, m_doc, m_idx);

        process();
    } else {
        process();
    }
}

void BlocksCollector::onHeading(MD::Heading *h)
{
    auto process = [&]() {
        QScopedValueRollback s(m_skipTopLevel, false);

        m_lastLine = h->startLine();

        QScopedValueRollback v(m_inParagraph, true);

        MD::Visitor::onParagraph(h->text().get(), false, true);
    };

    if (!m_skipTopLevel) {
        Appender<Heading, MD::Heading>
            a(*m_settings, m_pane, m_stack, h, m_hash, m_workingThread, *m_editor, m_doc, m_idx);

        process();
    } else {
        process();
    }
}

void BlocksCollector::onCode(MD::Code *c)
{
    Animator::animator().process();

    auto parent = m_stack.isEmpty() ? m_pane : m_stack.top();
    const auto useIdx = m_stack.size() == 1;

    auto block = new Code(*m_settings, c, m_workingThread, *m_editor, parent, m_doc, parent, m_pane);

    if (!useIdx) {
        parent->appendBlock(block);
    } else {
        if (m_idx == -1) {
            parent->appendBlock(block);
        } else {
            parent->insertBlockAt(m_idx++, block);
        }
    }

    block->show();

    m_hash->insert(c, parent->childrenBlocks().back());
}

void BlocksCollector::onInlineCode(MD::Code *c)
{
    if (m_lastLine != c->startLine()) {
        auto p = static_cast<Paragraph *>(m_stack.top());
        if (Text *tmp = p->count() == 0 ? nullptr : dynamic_cast<Text *>(p->blockAt(p->count() - 1)); tmp != nullptr) {
            tmp->appendSpace();
        } else {
            static_cast<Paragraph *>(m_stack.top())
                ->addBlock(QSharedPointer<Text>::create(*m_settings,
                                                        QString(1, MD::s_spaceChar),
                                                        nullptr,
                                                        m_currentLink,
                                                        m_workingThread,
                                                        m_stack.top()));
        }
    }

    InlineAppender<InlineCode, MD::Code> a(*m_settings, m_stack, c, m_currentLink, m_workingThread);

    m_lastLine = c->endLine();
}

void BlocksCollector::onBlockquote(MD::Blockquote *b)
{
    Appender<Blockquote, MD::Blockquote>
        a(*m_settings, m_pane, m_stack, b, m_hash, m_workingThread, *m_editor, m_doc, m_idx);

    MD::Visitor::onBlockquote(b);
}

void BlocksCollector::onList(MD::List *l)
{
    auto process = [&]() {
        QScopedValueRollback s(m_skipTopLevel, false);

        bool first = true;

        for (auto it = l->items().cbegin(), last = l->items().cend(); it != last; ++it) {
            if ((*it)->type() == MD::ItemType::ListItem) {
                auto *item = static_cast<MD::ListItem *>(it->get());

                onListItem(item, first, false, l->looseness());

                first = false;
            }
        }
    };

    if (!m_skipTopLevel) {
        Appender<List, MD::List>
            a(*m_settings, m_pane, m_stack, l, m_hash, m_workingThread, *m_editor, m_useHandle, m_doc, m_idx);

        process();
    } else {
        process();
    }
}

void BlocksCollector::onTable(MD::Table *t)
{
    Appender<Table, MD::Table>
        a(*m_settings, m_pane, m_stack, t, m_hash, m_workingThread, *m_editor, true, m_doc, m_idx);

    auto table = static_cast<Table *>(m_stack.top());

    int columns = 0;
    int row = 0;
    int column = 0;

    auto insertCell = [&](MD::TableCell *cell) {
        Animator::animator().process();

        m_stack.push(new TableCell(*m_settings,
                                   cell,
                                   row,
                                   column,
                                   m_workingThread,
                                   *m_editor,
                                   m_stack.top(),
                                   m_doc,
                                   m_stack.top(),
                                   m_pane));

        if (cell) {
            m_lastLine = cell->startLine();

            QScopedValueRollback v(m_inTableCell, true);

            MD::Visitor::onTableCell(cell);
        }

        table->insertCell(static_cast<TableCell *>(m_stack.top()), row, column);

        m_stack.pop();
    };

    for (auto th = (*t->rows().cbegin())->cells().cbegin(), last = (*t->rows().cbegin())->cells().cend(); th != last;
         ++th) {
        insertCell(th->get());

        ++column;
        ++columns;
    }

    column = 0;
    ++row;

    for (auto r = std::next(t->rows().cbegin()), rlast = t->rows().cend(); r != rlast; ++r) {
        for (auto c = (*r)->cells().cbegin(), clast = (*r)->cells().cend(); c != clast; ++c) {
            insertCell(c->get());

            ++column;

            if (column == columns) {
                break;
            }
        }

        for (; column < columns; ++column) {
            insertCell(nullptr);
        }

        column = 0;
        ++row;
    }
}

void BlocksCollector::onAnchor(MD::Anchor *)
{
}

void BlocksCollector::onRawHtml(MD::RawHtml *h)
{
    Animator::animator().process();

    auto parent = m_stack.isEmpty() ? m_pane : m_stack.top();

    if (m_inParagraph) {
        static_cast<Paragraph *>(parent)->addBlock(
            QSharedPointer<InlineRawHtml>::create(*m_settings, h, m_currentLink, m_workingThread, parent));
    } else if (m_inTableCell) {
        static_cast<TableCell *>(parent)->addBlock(
            QSharedPointer<InlineRawHtml>::create(*m_settings, h, m_currentLink, m_workingThread, parent));
    } else {
        const auto useIdx = m_stack.size() == 1;

        auto block = new RawHtml(*m_settings, h, m_workingThread, *m_editor, parent, m_doc, parent, m_pane);

        if (!useIdx) {
            parent->appendBlock(block);
        } else {
            if (m_idx == -1) {
                parent->appendBlock(block);
            } else {
                parent->insertBlockAt(m_idx++, block);
            }
        }

        block->show();

        m_hash->insert(h, parent->childrenBlocks().back());
    }

    m_lastLine = h->endLine();
}

void BlocksCollector::onHorizontalLine(MD::HorizontalLine *l)
{
    Appender<HorizontalLine, MD::HorizontalLine>
        a(*m_settings, m_pane, m_stack, l, m_hash, m_workingThread, *m_editor, m_doc, m_idx);
}

void BlocksCollector::onLink(MD::Link *l)
{
    if (!l->p()->isEmpty()) {
        QScopedValueRollback cl(m_currentLink, l);

        Visitor::onParagraph(l->p().get(), false, false);
    } else {
        static_cast<Paragraph *>(m_stack.top())
            ->addBlock(QSharedPointer<Text>::create(*m_settings, l->url(), nullptr, l, m_workingThread, m_stack.top()));
    }

    m_lastLine = l->endLine();
}

void BlocksCollector::onImage(MD::Image *i)
{
    InlineAppender<Image, MD::Image> a(*m_settings, m_stack, i, m_currentLink, m_workingThread);

    m_lastLine = i->endLine();
}

void BlocksCollector::onFootnoteRef(MD::FootnoteRef *ref)
{
    Animator::animator().process();

    auto parent = static_cast<Paragraph *>(m_stack.top());

    parent->addBlock(
        QSharedPointer<FootnoteRef>::create(*m_settings, *m_hash, doc(), ref, m_currentLink, m_workingThread, parent));

    m_lastLine = ref->endLine();

    auto f = doc()->footnotesMap()[ref->id()].footnote().get();

    if (f && !m_fns.contains(f)) {
        m_fns.append(f);
    }
}

void BlocksCollector::onListItem(MD::ListItem *i,
                                 bool first,
                                 bool skipOpeningWrap,
                                 MD::ListLooseness looseness)
{
    Appender<ListItem, MD::ListItem>
        a(*m_settings, m_pane, m_stack, i, m_hash, m_workingThread, *m_editor, true, m_doc, m_idx);

    MD::Visitor::onListItem(i, first, skipOpeningWrap, looseness);
}

void BlocksCollector::onYamlHeader(MD::YAMLHeader *h)
{
    Animator::animator().process();

    auto parent = m_stack.isEmpty() ? m_pane : m_stack.top();

    createYaml(*m_settings, h, parent, m_workingThread, *m_editor, m_doc, m_idx, m_pane, m_wd);

    m_hash->insert(h, parent->childrenBlocks().back());
}

} /* namespace MdEditor */
