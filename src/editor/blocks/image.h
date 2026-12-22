/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

// Qt include.
#include <QFutureWatcher>

namespace MD
{

class Image;

}

namespace MdEditor
{

struct NetRes {
    QByteArray m_data;
    bool m_isSvg = false;
};

//
// Image
//

//! Image.
class Image : public InlineBlock
{
    Q_OBJECT

public:
    Image(const Settings &s,
          MD::Image *i,
          QWidget *parent,
          MD::Link *inLink,
          QThread *thread,
          const EditorStuff &editor);
    ~Image() override;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    int heightForWidth(int w) const override;

    void updateWorkingDir(const QString &wd) override;

protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *e) override;

private:
    QByteArray loadImage(MD::Image *item,
                         bool *isSvg) const;
    QByteArray missingImage(bool *isSVg) const;
    QByteArray localImage(const QString &fileName,
                          bool svg,
                          bool zipped,
                          bool *setIsSvg) const;
    void applyImage();

private Q_SLOTS:
    void loadingFinished();

private:
    Q_DISABLE_COPY(Image)

    MD::Image *m_i = nullptr;
    QFutureWatcher<NetRes> *m_watcher = nullptr;
    NetRes m_data;
    QImage m_img;
    QImage m_scaled;
    QString m_wd;
}; // class Image

} /* namespace MdEditor */
