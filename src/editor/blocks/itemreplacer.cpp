/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "itemreplacer.h"
#include "block.h"
#include "blockspane.h"
#include "footnote.h"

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

Indexes findIndexes(QSharedPointer<MD::Document> doc,
                    QSharedPointer<MD::Item> item,
                    MD::Item *oldItem,
                    Indexes idxs)
{
    if (isBlock(item.get())) {
        auto block = item.staticCast<MD::Block>();

        qsizetype i = 0;
        const auto size = idxs.m_idxs.size() + 1;

        for (auto it = block->items().cbegin(), last = block->items().cend(); it != last; ++it) {
            idxs.m_idxs.append(i);

            if (it->get() == oldItem) {
                return idxs;
            }

            auto ret = findIndexes(doc, *it, oldItem, idxs);

            if (ret.m_idxs.size() > size) {
                return ret;
            }

            ++i;

            idxs.m_idxs.removeLast();
        }
    }

    return {};
}

Indexes findIndexes(QSharedPointer<MD::Document> doc,
                    MD::Item *oldItem)
{
    Indexes idxs;
    idxs.m_collection = Indexes::Item;

    qsizetype i = 0;
    const auto size = idxs.m_idxs.size() + 1;

    for (auto it = std::next(doc->items().cbegin()), last = doc->items().cend(); it != last; ++it) {
        idxs.m_idxs.append(i);

        if (it->get() == oldItem) {
            return idxs;
        }

        auto ret = findIndexes(doc, *it, oldItem, idxs);

        if (ret.m_idxs.size() > size) {
            return ret;
        }

        ++i;

        idxs.m_idxs.removeLast();
    }

    i = 0;
    idxs.m_collection = Indexes::Footnote;

    for (auto it = doc->footnotesMap().cbegin(), last = doc->footnotesMap().cend(); it != last; ++it) {
        idxs.m_idxs.append(i);

        auto ret = findIndexes(doc, it.value().footnote(), oldItem, idxs);

        if (ret.m_idxs.size() > size) {
            return ret;
        }

        ++i;

        idxs.m_idxs.removeLast();
    }

    return {};
}

Block *findParentBlock(const Indexes &idxs,
                       BlocksPane *pane,
                       QSharedPointer<MD::Document> doc)
{
    Block *root = pane;

    if (idxs.m_collection == Indexes::Item) {
        for (auto i = 0; i < idxs.m_idxs.size() - 1; ++i) {
            root = root->childrenBlocks().at(idxs.m_idxs.at(i));
        }
    } else {
        qsizetype i = 0;
        MD::Footnote *f = nullptr;

        for (auto it = doc->footnotesMap().cbegin(), last = doc->footnotesMap().cend(); it != last; ++it) {
            if (i == idxs.m_idxs.front()) {
                f = it.value().footnote().get();
                break;
            }

            ++i;
        }

        const auto first = pane->blockIndex(pane->firstFootnote());

        i = first;

        for (; i < pane->footnotesCount() + first; ++i) {
            root = pane->childrenBlocks().at(i);

            if (root->mdItem() == f) {
                break;
            }
        }

        for (auto i = 1; i < idxs.m_idxs.size() - 1; ++i) {
            root = root->childrenBlocks().at(idxs.m_idxs.at(i));
        }
    }

    return root;
}

MD::Item *findItem(const Indexes &idxs,
                   QSharedPointer<MD::Document> doc)
{
    MD::Item *root = nullptr;

    if (idxs.m_collection == Indexes::Item) {
        root = doc->items().at(idxs.m_idxs.front() + 1).get();
    } else {
        qsizetype i = 0;

        for (auto it = doc->footnotesMap().cbegin(), last = doc->footnotesMap().cend(); it != last; ++it) {
            if (i == idxs.m_idxs.front()) {
                root = it.value().footnote().get();
                break;
            }

            ++i;
        }
    }

    for (auto i = 1; i < idxs.m_idxs.size(); ++i) {
        if (isBlock(root)) {
            root = static_cast<MD::Block *>(root)->items().at(idxs.m_idxs[i]).get();
        } else {
            root = nullptr;
            break;
        }
    }

    return root;
}

Replaced replace(QSharedPointer<MD::Document> doc,
                 QSharedPointer<MD::Item> newItem,
                 const Indexes &idxs)
{
    Replaced ret;

    if (idxs.m_collection == Indexes::Item) {
        if (idxs.m_idxs.size() > 1) {
            ret.m_parent = static_cast<MD::Block *>(doc->items().at(idxs.m_idxs.front() + 1).get());
        } else {
            ret.m_parent = doc.get();
        }
    } else {
        qsizetype i = 0;

        for (auto it = doc->footnotesMap().cbegin(), last = doc->footnotesMap().cend(); it != last; ++it) {
            if (i == idxs.m_idxs.front()) {
                ret.m_parent = it.value().footnote().get();
                break;
            }
        }
    }

    for (auto i = 1; i < idxs.m_idxs.size() - 1; ++i) {
        ret.m_parent = static_cast<MD::Block *>(ret.m_parent->items().at(idxs.m_idxs.at(i)).get());
    }

    auto items = ret.m_parent->items();
    const auto idx = idxs.m_idxs.size() > 1 ? idxs.m_idxs.back() : idxs.m_idxs.back() + 1;
    ret.m_current = items.at(idx).get();
    processHeading(doc, ret.m_current, newItem);
    items[idx] = newItem;
    ret.m_parent->setItems(items);

    return ret;
}

} /* namespace MdEditor */
