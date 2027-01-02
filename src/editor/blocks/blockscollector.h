/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md4qt include.
#include <md4qt/src/visitor.h>

// Qt include.
#include <QStack>

QT_BEGIN_NAMESPACE
class QThread;
QT_END_NAMESPACE

namespace MdEditor
{

class BlocksPane;
class Block;
class Settings;
struct EditorStuff;
class TableCell;

//
// BlocksCollector
//

//! Collects blocks from MD::Document.
class BlocksCollector : public MD::Visitor
{
public:
    BlocksCollector();
    ~BlocksCollector() override;

    //! Collect blocks.
    void collect(QHash<MD::Item *,
                       Block *> &hash,
                 const Settings &settings,
                 QSharedPointer<MD::Document> doc,
                 BlocksPane *pane,
                 QThread *workingThread,
                 const EditorStuff &editor,
                 const QString &wd);

    //! Collect blocks.
    void collect(QHash<MD::Item *,
                       Block *> &hash,
                 const Settings &settings,
                 QSharedPointer<MD::Document> doc,
                 BlocksPane *pane,
                 Block *parent,
                 QThread *workingThread,
                 const EditorStuff &editor,
                 QSharedPointer<MD::Document> collectFrom,
                 qsizetype idx,
                 const QString &wd);

    //! Collect blocks.
    void collect(QHash<MD::Item *,
                       Block *> &hash,
                 const Settings &settings,
                 MD::Block *block,
                 Block *collection,
                 QThread *workingThread,
                 bool skipTopLevel,
                 bool useHandle,
                 const EditorStuff &editor,
                 QSharedPointer<MD::Document> doc,
                 const QString &wd);

    //! Collect blocks.
    void collect(const Settings &settings,
                 TableCell *parent,
                 MD::Paragraph *p,
                 QThread *workingThread,
                 const QString &wd);

    //! Collect blocks.
    void collect(const Settings &settings,
                 TableCell *parent,
                 MD::TableCell *c,
                 QThread *workingThread,
                 const QString &wd);

private:
    void processFootnotes();
    void processRefs(QSharedPointer<MD::Document> doc,
                     const QString &wd,
                     bool excludeDupl);

protected:
    void onAddLineEnding() override;
    void onUserDefined(MD::Item *item) override;
    void onText(MD::Text *t) override;
    void onMath(MD::Math *m) override;
    void onLineBreak(MD::LineBreak *b) override;
    void onParagraph(MD::Paragraph *p,
                     bool wrap,
                     bool skipOpeningWrap = false) override;
    void onHeading(MD::Heading *h) override;
    void onCode(MD::Code *c) override;
    void onInlineCode(MD::Code *c) override;
    void onBlockquote(MD::Blockquote *b) override;
    void onList(MD::List *l) override;
    void onTable(MD::Table *t) override;
    void onAnchor(MD::Anchor *a) override;
    void onRawHtml(MD::RawHtml *h) override;
    void onHorizontalLine(MD::HorizontalLine *l) override;
    void onLink(MD::Link *l) override;
    void onImage(MD::Image *i) override;
    void onFootnoteRef(MD::FootnoteRef *ref) override;
    void onListItem(MD::ListItem *i,
                    bool first,
                    bool skipOpeningWrap = false,
                    MD::ListLooseness looseness = MD::ListLooseness::Unknown) override;
    void onYamlHeader(MD::YAMLHeader *h) override;

private:
    Q_DISABLE_COPY(BlocksCollector)

    BlocksPane *m_pane;
    const Settings *m_settings = nullptr;
    const EditorStuff *m_editor = nullptr;
    QThread *m_workingThread = nullptr;
    QStack<Block *> m_stack;
    QVector<MD::Footnote *> m_fns;
    qsizetype m_lastLine = -1;
    bool m_inParagraph = false;
    bool m_inTableCell = false;
    bool m_skipTopLevel = false;
    bool m_useHandle = true;
    MD::Link *m_currentLink = nullptr;
    QHash<MD::Item *, Block *> *m_hash = nullptr;
    QSharedPointer<MD::Document> m_doc;
    qsizetype m_idx = -1;
    QString m_wd;
}; // class BlocksCollector

} /* namespace MdEditor */
