/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollector.h"
#include "blockscollection.h"
#include "blockspane.h"
#include "blockquote.h"
#include "paragraph.h"
#include "footnote.h"
#include "list.h"
#include "listitem.h"
#include "table.h"
#include "tablecell.h"

namespace MdEditor
{

template <class T>
struct Appender
{
    Appender(BlocksPane *pane, QStack<BlocksCollection *> &stack)
        : m_stack(stack)
    {
        auto parent = m_stack.isEmpty() ? pane : m_stack.top();

        m_stack.push(new T(parent));

        parent->appendBlock(m_stack.top());
    }

    ~Appender()
    {
        m_stack.pop();
    }

    QStack<BlocksCollection *> &m_stack;
};

BlocksCollector::BlocksCollector() = default;
BlocksCollector::~BlocksCollector() = default;

void BlocksCollector::collect(QSharedPointer<MD::Document> doc,
                              BlocksPane *pane)
{
    m_pane = pane;

    MD::Visitor::process(doc);
}

void BlocksCollector::onAddLineEnding()
{
}

void BlocksCollector::onUserDefined(MD::Item *)
{
}

void BlocksCollector::onText(MD::Text *t)
{
}

void BlocksCollector::onMath(MD::Math *m)
{
}

void BlocksCollector::onLineBreak(MD::LineBreak *b)
{
}

void BlocksCollector::onParagraph(MD::Paragraph *p,
                                  bool wrap,
                                  bool skipOpeningWrap)
{
    Appender<Paragraph> a(m_pane, m_stack);

    MD::Visitor::onParagraph(p, wrap, skipOpeningWrap);
}

void BlocksCollector::onHeading(MD::Heading *h)
{
}

void BlocksCollector::onCode(MD::Code *c)
{
}

void BlocksCollector::onInlineCode(MD::Code *c)
{
}

void BlocksCollector::onBlockquote(MD::Blockquote *b)
{
    Appender<Blockquote> a(m_pane, m_stack);

    MD::Visitor::onBlockquote(b);
}

void BlocksCollector::onList(MD::List *l)
{
    Appender<List> a(m_pane, m_stack);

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
    Appender<Table> a(m_pane, m_stack);

    int columns = 0;

    for (auto th = (*t->rows().cbegin())->cells().cbegin(), last = (*t->rows().cbegin())->cells().cend(); th != last;
         ++th) {
        this->onTableCell(th->get());

        ++columns;
    }

    for (auto r = std::next(t->rows().cbegin()), rlast = t->rows().cend(); r != rlast; ++r) {
        int i = 0;

        for (auto c = (*r)->cells().cbegin(), clast = (*r)->cells().cend(); c != clast; ++c) {
            this->onTableCell(c->get());

            ++i;

            if (i == columns) {
                break;
            }
        }
    }
}

void BlocksCollector::onAnchor(MD::Anchor *)
{
}

void BlocksCollector::onRawHtml(MD::RawHtml *h)
{
}

void BlocksCollector::onHorizontalLine(MD::HorizontalLine *l)
{
}

void BlocksCollector::onLink(MD::Link *l)
{
}

void BlocksCollector::onImage(MD::Image *i)
{
}

void BlocksCollector::onFootnoteRef(MD::FootnoteRef *ref)
{
}

void BlocksCollector::onListItem(MD::ListItem *i,
                                 bool first,
                                 bool skipOpeningWrap,
                                 MD::ListLooseness looseness)
{
    Appender<ListItem> a(m_pane, m_stack);

    MD::Visitor::onListItem(i, first, skipOpeningWrap, looseness);
}

void BlocksCollector::onTableCell(MD::TableCell *c)
{
    Appender<TableCell> a(m_pane, m_stack);

    MD::Visitor::onTableCell(c);
}

void BlocksCollector::onFootnote(MD::Footnote *f)
{
    Appender<Footnote> a(m_pane, m_stack);

    MD::Visitor::onFootnote(f);
}

void BlocksCollector::onYamlHeader(MD::YAMLHeader *h)
{
}

} /* namespace MdEditor */
