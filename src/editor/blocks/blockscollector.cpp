/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollector.h"
#include "../settings.h"
#include "blockquote.h"
#include "blockscollection.h"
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
#include <QScopedValueRollback>

namespace MdEditor
{

template<class T, class I>
struct Appender {
    Appender(const Settings &s,
             BlocksPane *pane,
             QStack<BlocksCollection *> &stack,
             I *i,
             QHash<MD::Item *,
                   BlockBase *> *hash)
        : m_stack(stack)
    {
        auto parent = m_stack.isEmpty() ? pane : m_stack.top();

        m_stack.push(new T(s, i, parent));

        parent->appendBlock(m_stack.top());

        if (hash) {
            hash->insert(i, m_stack.top());
        }
    }

    ~Appender()
    {
        m_stack.pop();
    }

    QStack<BlocksCollection *> &m_stack;
};

template<class T, class I>
struct InlineAppender {
    InlineAppender(const Settings &s,
                   BlocksPane *pane,
                   QStack<BlocksCollection *> &stack,
                   I *i,
                   MD::Link *currentLink)
    {
        auto parent = stack.isEmpty() ? pane : stack.top();

        parent->appendBlock(new T(s, i, parent, currentLink));
    }
};

BlocksCollector::BlocksCollector() = default;
BlocksCollector::~BlocksCollector() = default;

void BlocksCollector::collect(QHash<MD::Item *,
                                    BlockBase *> &hash,
                              const Settings &settings,
                              QSharedPointer<MD::Document> doc,
                              BlocksPane *pane)
{
    m_pane = pane;

    m_settings = &settings;
    m_hash = &hash;
    m_hash->clear();

    MD::Visitor::process(doc);

    if (!m_fns.isEmpty()) {
        m_pane->appendBlock(new FootnotesLine(*m_settings, m_pane));

        int i = 1;

        for (auto it = m_fns.cbegin(), last = m_fns.cend(); it != last; ++it) {
            m_stack.push(new Footnote(*m_settings, i++, m_fns.size(), it->get(), m_pane));

            m_pane->appendBlock(m_stack.top());

            onFootnote(it->get());

            m_stack.pop();
        }

        m_fns.clear();
    }
}

void BlocksCollector::collect(QHash<MD::Item *,
                                    BlockBase *> &hash,
                              const Settings &settings,
                              MD::Block *block,
                              BlocksCollection *collection)
{
    m_settings = &settings;
    m_pane = nullptr;
    m_stack.push(collection);
    m_hash = &hash;
    m_hash->clear();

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

        InlineAppender<Emoji, MdPdf::EmojiItem> a(*m_settings, m_pane, m_stack, e, m_currentLink);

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
            m_stack.top()->appendBlock(
                new Text(*m_settings, QString(1, MD::s_spaceChar), t, m_stack.top(), m_currentLink));
        }
    }

    m_lastLine = t->startLine();

    const auto words = t->text().split(MD::s_spaceChar, Qt::SkipEmptyParts);

    bool first = true;

    for (const auto &w : words) {
        if (!first) {
            static_cast<Text *>(m_stack.top()->childrenBlocks().back())->appendSpace();
        }

        first = false;

        m_stack.top()->appendBlock(new Text(*m_settings, w, t, m_stack.top(), m_currentLink));
    }

    if (t->text().length() > 1 && t->text()[t->text().length() - 1] == MD::s_spaceChar) {
        static_cast<Text *>(m_stack.top()->childrenBlocks().back())->appendSpace();
    }
}

void BlocksCollector::onMath(MD::Math *m)
{
    InlineAppender<Math, MD::Math> a(*m_settings, m_pane, m_stack, m, m_currentLink);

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

    QApplication::processEvents();

    Appender<Paragraph, MD::Paragraph> a(*m_settings, m_pane, m_stack, p, m_hash);

    m_lastLine = p->startLine();

    MD::Visitor::onParagraph(p, wrap, skipOpeningWrap);
}

void BlocksCollector::onHeading(MD::Heading *h)
{
    QApplication::processEvents();

    Appender<Heading, MD::Heading> a(*m_settings, m_pane, m_stack, h, m_hash);

    m_lastLine = h->startLine();

    QScopedValueRollback v(m_inParagraph, true);

    MD::Visitor::onParagraph(h->text().get(), false, true);
}

void BlocksCollector::onCode(MD::Code *c)
{
    auto parent = m_stack.isEmpty() ? m_pane : m_stack.top();

    parent->appendBlock(new Code(*m_settings, c, parent));

    if (m_hash) {
        m_hash->insert(c, parent->childrenBlocks().back());
    }
}

void BlocksCollector::onInlineCode(MD::Code *c)
{
    if (m_lastLine != c->startLine()) {
        auto &children = m_stack.top()->childrenBlocks();
        if (Text *tmp = children.isEmpty() ? nullptr : dynamic_cast<Text *>(children.back()); tmp != nullptr) {
            tmp->appendSpace();
        } else {
            m_stack.top()->appendBlock(
                new Text(*m_settings, QString(1, MD::s_spaceChar), nullptr, m_stack.top(), m_currentLink));
        }
    }

    InlineAppender<InlineCode, MD::Code> a(*m_settings, m_pane, m_stack, c, m_currentLink);

    m_lastLine = c->endLine();
}

void BlocksCollector::onBlockquote(MD::Blockquote *b)
{
    QApplication::processEvents();

    Appender<Blockquote, MD::Blockquote> a(*m_settings, m_pane, m_stack, b, m_hash);

    MD::Visitor::onBlockquote(b);
}

void BlocksCollector::onList(MD::List *l)
{
    QApplication::processEvents();

    Appender<List, MD::List> a(*m_settings, m_pane, m_stack, l, m_hash);

    bool first = true;

    for (auto it = l->items().cbegin(), last = l->items().cend(); it != last; ++it) {
        if ((*it)->type() == MD::ItemType::ListItem) {
            auto *item = static_cast<MD::ListItem *>(it->get());

            onListItem(item, first, false, l->looseness());

            first = false;
        }
    }
}

void BlocksCollector::onTable(MD::Table *t)
{
    QApplication::processEvents();

    Appender<Table, MD::Table> a(*m_settings, m_pane, m_stack, t, m_hash);

    auto table = static_cast<Table *>(m_stack.top());

    int columns = 0;
    int row = 0;
    int column = 0;

    auto insertCell = [&](MD::TableCell *cell) {
        m_stack.push(new TableCell(*m_settings, cell, row, column, m_stack.top()));

        if (cell) {
            m_lastLine = cell->startLine();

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
    auto parent = m_stack.isEmpty() ? m_pane : m_stack.top();

    if (m_inParagraph) {
        parent->appendBlock(new InlineRawHtml(*m_settings, h, true, parent, m_currentLink));
    } else {
        parent->appendBlock(new RawHtml(*m_settings, h, parent));

        if (m_hash) {
            m_hash->insert(h, parent->childrenBlocks().back());
        }
    }

    m_lastLine = h->endLine();
}

void BlocksCollector::onHorizontalLine(MD::HorizontalLine *l)
{
    InlineAppender<HorizontalLine, MD::HorizontalLine> a(*m_settings, m_pane, m_stack, l, m_currentLink);
}

void BlocksCollector::onLink(MD::Link *l)
{
    if (!l->p()->isEmpty()) {
        QScopedValueRollback cl(m_currentLink, l);

        Visitor::onParagraph(l->p().get(), false, false);
    } else {
        m_stack.top()->appendBlock(new Text(*m_settings, l->url(), nullptr, m_stack.top(), l));
    }

    m_lastLine = l->endLine();
}

void BlocksCollector::onImage(MD::Image *i)
{
    InlineAppender<Image, MD::Image> a(*m_settings, m_pane, m_stack, i, m_currentLink);

    m_lastLine = i->endLine();
}

void BlocksCollector::onFootnoteRef(MD::FootnoteRef *ref)
{
    InlineAppender<FootnoteRef, MD::FootnoteRef> a(*m_settings, m_pane, m_stack, ref, m_currentLink);

    m_lastLine = ref->endLine();

    if (doc()->footnotesMap().contains(ref->id())) {
        m_fns.append(doc()->footnotesMap()[ref->id()].footnote());
    }
}

void BlocksCollector::onListItem(MD::ListItem *i,
                                 bool first,
                                 bool skipOpeningWrap,
                                 MD::ListLooseness looseness)
{
    Appender<ListItem, MD::ListItem> a(*m_settings, m_pane, m_stack, i, m_hash);

    MD::Visitor::onListItem(i, first, skipOpeningWrap, looseness);
}

void BlocksCollector::onYamlHeader(MD::YAMLHeader *h)
{
    auto parent = m_stack.isEmpty() ? m_pane : m_stack.top();

    parent->appendBlock(new Yaml(*m_settings, h, parent));

    if (m_hash) {
        m_hash->insert(h, parent->childrenBlocks().back());
    }
}

} /* namespace MdEditor */
