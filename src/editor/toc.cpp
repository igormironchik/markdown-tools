/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "toc.h"

// md-pdf-lib include.
#include <md-pdf-lib/src/utils.h>

// C++ include.
#include <functional>

// Skia include.
#include <modules/skunicode/include/SkUnicode_icu.h>

namespace MdEditor
{

bool operator==(const TocStringLevel &s1,
                const TocStringLevel &s2)
{
    return (s1.m_level == s2.m_level && s1.m_str == s2.m_str);
}

bool operator!=(const TocStringLevel &s1,
                const TocStringLevel &s2)
{
    return !(s1 == s2);
}

bool operator==(const StringData &d1,
                const StringData &d2)
{
    return (d1.m_data == d2.m_data);
}

bool operator!=(const StringData &d1,
                const StringData &d2)
{
    return !(d1 == d2);
}

bool operator==(const UnitData &u1,
                const UnitData &u2)
{
    return (u1.m_text == u2.m_text && u1.m_code == u2.m_code && u1.m_isRightToLeft == u2.m_isRightToLeft);
}

bool operator!=(const UnitData &u1,
                const UnitData &u2)
{
    return !(u1 == u2);
}

StringData::StringData(const QString &t,
                       bool c,
                       bool rtl,
                       sk_sp<SkUnicode> unicode)
    : m_data({t,
              c,
              rtl})
    , m_splittedText(MdPdf::splitString(m_data.m_text,
                                        true,
                                        unicode,
                                        rtl))
{
    MdPdf::orderWords(m_splittedText, m_data.m_isRightToLeft);
}

//
// TocData
//

TocData::TocData(const StringDataVec &t,
                 long long int l,
                 int v,
                 const QString &shortId,
                 const QString &id,
                 const QString &label,
                 TocData *p)
    : m_text(t)
    , m_id(id)
    , m_shortId(shortId)
    , m_label(label)
    , m_line(l)
    , m_level(v)
    , m_parent(p)
{
}

QString TocData::concatenatedText() const
{
    QString tmp;
    bool first = true;

    for (const auto &t : std::as_const(m_text)) {
        if (!first) {
            tmp.append(QStringLiteral(" "));
        }

        tmp.append(t.m_data.m_text);

        first = false;
    }

    return tmp;
}

//
// TocModelPrivate
//

struct TocModelPrivate {
    TocModelPrivate(TocModel *parent)
        : m_q(parent)
        , m_unicode(SkUnicodes::ICU::Make())
    {
    }

    QString labelToId(const QString &label) const
    {
        auto id = label;

        if (id.startsWith(QStringLiteral("#"))) {
            id.remove(0, 1);
        }

        return id;
    }

    QString labelToShortId(const QString &label) const
    {
        const auto id = labelToId(label);

        const auto idx = id.indexOf(QLatin1Char('/'));

        if (idx != -1) {
            return id.sliced(0, idx).toLower();
        }

        return {};
    }

    //! Parent.
    TocModel *m_q;
    //! Model's m_data.
    std::vector<std::shared_ptr<TocData>> m_data;
    //! Unicode.
    sk_sp<SkUnicode> m_unicode;
}; // struct TocModelPrivate

//
// TocModel
//

TocModel::TocModel(QObject *parent)
    : QAbstractItemModel(parent)
    , m_d(new TocModelPrivate(this))
{
}

TocModel::~TocModel()
{
}

sk_sp<SkUnicode> TocModel::unicode() const
{
    return m_d->m_unicode;
}

void TocModel::addTopLevelItem(const StringDataVec &text,
                               long long int line,
                               int level,
                               const QString &label)
{
    beginInsertRows(QModelIndex(), m_d->m_data.size(), m_d->m_data.size());
    m_d->m_data.push_back(
        std::make_shared<TocData>(text, line, level, m_d->labelToShortId(label), m_d->labelToId(label), label));
    endInsertRows();
}

void TocModel::addChildItem(const QModelIndex &parent,
                            const StringDataVec &text,
                            long long int line,
                            int level,
                            const QString &label)
{
    auto data = static_cast<TocData *>(parent.internalPointer());

    beginInsertRows(parent, data->m_children.size(), data->m_children.size());
    data->m_children.push_back(
        std::make_shared<TocData>(text, line, level, m_d->labelToShortId(label), m_d->labelToId(label), label, data));
    endInsertRows();
}

TocStringLevelVec TocModel::tocStrings() const
{
    TocStringLevelVec vec;

    std::function<void(const std::vector<std::shared_ptr<TocData>> &)> walk;

    walk = [&](const std::vector<std::shared_ptr<TocData>> &data) {
        for (const auto &d : data) {
            vec.push_back({d->m_text, d->m_level});

            if (!d->m_children.empty()) {
                walk(d->m_children);
            }
        }
    };

    walk(m_d->m_data);

    return vec;
}

void TocModel::updateTocLines(const TocStringLevelVec &vec)
{
    qsizetype idx = 0;

    std::function<void(const std::vector<std::shared_ptr<TocData>> &)> walk;

    walk = [&](const std::vector<std::shared_ptr<TocData>> &data) {
        for (auto it = data.cbegin(), last = data.cend(); it != last; ++it) {
            (*it)->m_line = vec.at(idx++).m_line;

            if (!(*it)->m_children.empty()) {
                walk((*it)->m_children);
            }
        }
    };

    walk(m_d->m_data);
}

void TocModel::clear()
{
    beginResetModel();
    m_d->m_data.clear();
    endResetModel();
}

int TocModel::level(const QModelIndex &index) const
{
    return static_cast<TocData *>(index.internalPointer())->m_level;
}

int TocModel::lineNumber(const QModelIndex &index) const
{
    return static_cast<TocData *>(index.internalPointer())->m_line;
}

const QString &TocModel::label(const QModelIndex &index) const
{
    return static_cast<TocData *>(index.internalPointer())->m_label;
}

StringDataVec &TocModel::stringData(const QModelIndex &index) const
{
    return static_cast<TocData *>(index.internalPointer())->m_text;
}

const QString &TocModel::id(const QModelIndex &index) const
{
    return static_cast<TocData *>(index.internalPointer())->m_id;
}

const QString &TocModel::shortId(const QModelIndex &index) const
{
    return static_cast<TocData *>(index.internalPointer())->m_shortId;
}

int TocModel::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid()) {
        return m_d->m_data.size();
    } else {
        return static_cast<TocData *>(parent.internalPointer())->m_children.size();
    }
}

int TocModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)

    return 1;
}

QVariant TocModel::data(const QModelIndex &index,
                        int role) const
{
    if (role == Qt::DisplayRole) {
        return static_cast<TocData *>(index.internalPointer())->concatenatedText();
    } else {
        return QVariant();
    }
}

bool TocModel::setData(const QModelIndex &index,
                       const QVariant &value,
                       int role)
{
    Q_UNUSED(index)
    Q_UNUSED(value)
    Q_UNUSED(role)

    return true;
}

Qt::ItemFlags TocModel::flags(const QModelIndex &index) const
{
    return (Qt::ItemIsSelectable | Qt::ItemIsEnabled);
}

QVariant TocModel::headerData(int section,
                              Qt::Orientation orientation,
                              int role) const
{
    Q_UNUSED(section)
    Q_UNUSED(orientation)
    Q_UNUSED(role)

    return {};
}

QModelIndex TocModel::index(int row,
                            int column,
                            const QModelIndex &parent) const
{
    if (!parent.isValid()) {
        return createIndex(row, column, m_d->m_data[row].get());
    } else {
        auto data = static_cast<TocData *>(parent.internalPointer());

        return createIndex(row, column, data->m_children[row].get());
    }
}

QModelIndex TocModel::parent(const QModelIndex &index) const
{
    auto data = static_cast<TocData *>(index.internalPointer());

    if (data->m_parent) {
        int row = -1;

        if (data->m_parent->m_parent) {
            row = std::distance(data->m_parent->m_parent->m_children.cbegin(),
                                std::find_if(data->m_parent->m_parent->m_children.cbegin(),
                                             data->m_parent->m_parent->m_children.cend(),
                                             [data](const auto &dd) {
                                                 return (data->m_parent->m_line == dd->m_line);
                                             }));
        } else {
            row = std::distance(m_d->m_data.cbegin(),
                                std::find_if(m_d->m_data.cbegin(), m_d->m_data.cend(), [data](const auto &dd) {
                                    return (data->m_parent->m_line == dd->m_line);
                                }));
        }

        return createIndex(row, 0, data->m_parent);
    } else {
        return QModelIndex();
    }
}

} /* namespace MdEditor */
