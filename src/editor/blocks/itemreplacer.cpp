/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "itemreplacer.h"

namespace MdEditor
{

inline bool isBlock(MD::Item *item)
{
    switch (item->type()) {
    case MD::ItemType::Blockquote:
    case MD::ItemType::ListItem:
    case MD::ItemType::List:
    case MD::ItemType::Table:
    case MD::ItemType::Footnote:
        return true;

    default:
        return false;
    }
}

void processHeading(QSharedPointer<MD::Document> doc,
                    MD::Item *oldItem,
                    QSharedPointer<MD::Item> item)
{
    if (oldItem->type() == MD::ItemType::Heading) {
        const auto h = static_cast<MD::Heading *>(oldItem);

        auto headings = doc->labeledHeadings();

        for (const auto &l : std::as_const(h->labelVariants())) {
            const auto it = headings.find(l);

            if (it != headings.end()) {
                headings.remove(it.key());
            }
        }

        if (item->type() == MD::ItemType::Heading) {
            const auto h = item.staticCast<MD::Heading>();

            for (const auto &l : std::as_const(h->labelVariants())) {
                headings.insert(l, h);
            }
        }

        doc->setLabeledHeadings(headings);
    }
}

std::pair<MD::Block *,
          qsizetype>
replace(QSharedPointer<MD::Document> doc,
        QSharedPointer<MD::Item> item,
        MD::Item *oldItem,
        QSharedPointer<MD::Item> newItem)
{
    if (isBlock(item.get())) {
        auto block = item.staticCast<MD::Block>();

        qsizetype i = 0;

        MD::Block::Items items = block->items();

        for (auto it = items.begin(), last = items.end(); it != last; ++it) {
            if (it->get() == oldItem) {
                processHeading(doc, oldItem, newItem);

                *it = newItem;

                block->setItems(items);

                return std::make_pair(block.get(), i);
            }

            auto p = replace(doc, *it, oldItem, newItem);

            if (p.first) {
                return p;
            }

            ++i;
        }
    }

    return std::make_pair(nullptr, -1);
}

std::pair<MD::Block *,
          qsizetype>
replace(QSharedPointer<MD::Document> doc,
        MD::Item *oldItem,
        QSharedPointer<MD::Item> newItem)
{
    qsizetype i = 0;

    MD::Block::Items items = doc->items();

    for (auto it = items.begin(), last = items.end(); it != last; ++it) {
        if (it->get() == oldItem) {
            processHeading(doc, oldItem, newItem);

            *it = newItem;

            doc->setItems(items);

            return std::make_pair(doc.get(), i);
        }

        auto p = replace(doc, *it, oldItem, newItem);

        if (p.first) {
            return p;
        }

        ++i;
    }

    for (auto it = doc->footnotesMap().begin(), last = doc->footnotesMap().end(); it != last; ++it) {
        auto p = replace(doc, it.value().footnote(), oldItem, newItem);

        if (p.first) {
            return p;
        }
    }

    return std::make_pair(nullptr, -1);
}

} /* namespace MdEditor */
