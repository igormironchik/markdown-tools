/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "blockscollector.h"
#include "blockbase.h"
#include "blockspane.h"

namespace MdEditor
{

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
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

    MD::Visitor::onParagraph(p, wrap, skipOpeningWrap);

    m_stack.pop();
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
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

    MD::Visitor::onBlockquote(b);

    m_stack.pop();
}

void BlocksCollector::onList(MD::List *l)
{
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

    bool first = true;

    for (auto it = l->items().cbegin(), last = l->items().cend(); it != last; ++it) {
        if ((*it)->type() == MD::ItemType::ListItem) {
            auto *item = static_cast<MD::ListItem *>(it->get());

            onListItem(item, first, false, l->looseness());

            first = false;
        }
    }

    m_stack.pop();
}

void BlocksCollector::onTable(MD::Table *t)
{
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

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

    m_stack.pop();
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
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

    MD::Visitor::onListItem(i, first, skipOpeningWrap, looseness);

    m_stack.pop();
}

void BlocksCollector::onTableCell(MD::TableCell *c)
{
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

    MD::Visitor::onTableCell(c);

    m_stack.pop();
}

void BlocksCollector::onFootnote(MD::Footnote *f)
{
    m_stack.push(
        new BlockBase(m_stack.isEmpty() ? static_cast<QWidget *>(m_pane) : static_cast<QWidget *>(m_stack.top())));

    MD::Visitor::onFootnote(f);

    m_stack.pop();
}

void BlocksCollector::onYamlHeader(MD::YAMLHeader *h)
{
}

} /* namespace MdEditor */
