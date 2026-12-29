/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// shared include.
#include "utils.h"

// Skia include.
#include <modules/skunicode/include/SkUnicode_icu.h>

// Qt include.
#include <QAbstractItemModel>
#include <QRect>
#include <QScopedPointer>

namespace MdPdf
{

struct Word;

}

namespace MdEditor
{

//
// StringData
//

//! ToC tree view item data.
struct UnitData {
    //! Text.
    QString m_text;
    //! Is it a code?
    bool m_code = false;
    //! Is RTL?
    bool m_isRightToLeft = false;
};

bool operator==(const UnitData &u1,
                const UnitData &u2);
bool operator!=(const UnitData &u1,
                const UnitData &u2);

//! ToC tree view full data.
struct StringData {
    StringData(const QString &t,
               bool c,
               bool rtl,
               sk_sp<SkUnicode> unicode);

    //! Non-splitted text.
    UnitData m_data;
    //! Already splitted text.
    QVector<MdPdf::Word> m_splittedText;
    //! Rectangles for code.
    QVector<QRect> m_backgroundRects;
    //! Text rects with corresponding data.
    QVector<QPair<QRect, UnitData>> m_textRects;
}; // struct StringData

bool operator==(const StringData &d1,
                const StringData &d2);
bool operator!=(const StringData &d1,
                const StringData &d2);

//! Vector of string data for ToC tree view item.
using StringDataVec = QVector<StringData>;

//
// TocStringLevel
//

//! Auxiliary struct for comparing ToC data.
struct TocStringLevel {
    //! ToC text.
    StringDataVec m_str;
    //! Heading level.
    int m_level;
    //! Line number.
    long long int m_line = -1;
}; // struct TocStringLevel

bool operator==(const TocStringLevel &s1,
                const TocStringLevel &s2);
bool operator!=(const TocStringLevel &s1,
                const TocStringLevel &s2);

//! Vector of all string data of items in ToC.
using TocStringLevelVec = QVector<TocStringLevel>;

//
// TocData
//

//! Data for ToC item in the model.
struct TocData {
    TocData(const StringDataVec &t,
            long long int l,
            int v,
            const QString &shortId,
            const QString &id,
            const QString &label,
            TocData *p = nullptr);

    //! \return COncatenated text.
    QString concatenatedText() const;

    //! Text data.
    StringDataVec m_text;
    //! ID of item.
    QString m_id;
    //! Short ID.
    QString m_shortId;
    //! Original label.
    QString m_label;
    //! Line number.
    long long int m_line = -1;
    //! Heading level.
    int m_level = -1;
    //! Pointer to parent.
    TocData *m_parent = nullptr;
    //! Children.
    std::vector<std::shared_ptr<TocData>> m_children;
}; // struct TocData

//
// TocModel
//

struct TocModelPrivate;

//! Model for ToC.
class TocModel final : public QAbstractItemModel
{
public:
    explicit TocModel(QObject *parent);
    ~TocModel() override;

    //! \return Unicode.
    sk_sp<SkUnicode> unicode() const;

    //! Add top-level item.
    void addTopLevelItem(const StringDataVec &text,
                         long long int line,
                         int level,
                         const QString &label);
    //! Add child item.
    void addChildItem(const QModelIndex &parent,
                      const StringDataVec &text,
                      long long int line,
                      int level,
                      const QString &label);

    //! \return ToC strings for comparing.
    TocStringLevelVec tocStrings() const;

    //! Update line numbers of headings.
    void updateTocLines(const TocStringLevelVec &vec);

    //! Clear.
    void clear();
    //! \return Level.
    int level(const QModelIndex &index) const;
    //! \return Line number.
    int lineNumber(const QModelIndex &index) const;
    //! \return Original label.
    const QString &label(const QModelIndex &index) const;
    //! \return String data.
    StringDataVec &stringData(const QModelIndex &index) const;
    //! \return ID.
    const QString &id(const QModelIndex &index) const;
    //! \return Short ID.
    const QString &shortId(const QModelIndex &index) const;

    //! \return Count of the rows.
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    //! \return Count of the columns.
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    //! \return Data by the given index and role.
    QVariant data(const QModelIndex &index,
                  int role = Qt::DisplayRole) const override;
    //! Set data.
    bool setData(const QModelIndex &index,
                 const QVariant &value,
                 int role = Qt::EditRole) override;
    //! \return Flags.
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    //! \return Header data.
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    //! \return Index.
    QModelIndex index(int row,
                      int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    //! \return Parent index.
    QModelIndex parent(const QModelIndex &index) const override;

private:
    QScopedPointer<TocModelPrivate> m_d;

    Q_DISABLE_COPY(TocModel)
}; // class TocModel

} /* namespace MdEditor */
