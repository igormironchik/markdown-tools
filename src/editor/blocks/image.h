/*
    SPDX-FileCopyrightText: 2027 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

// Qt include.
#include <QFutureWatcher>
#include <QImage>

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
public:
    Image(const Settings &s,
          MD::Image *i,
          MD::Link *inLink,
          QThread *thread,
          QWidget *parent);
    ~Image() override;

    void updateWorkingDir(const QString &wd) override;
    void draw(QPainter &p,
              bool highlightLink) override;
    QSize size() const override;
    int heightForWidth(int w) const override;
    void tryResize(int w) override;

private:
    QByteArray loadImage(MD::Image *item,
                         bool *isSvg) const;
    QByteArray missingImage(bool *isSVg) const;
    QByteArray localImage(const QString &fileName,
                          bool svg,
                          bool zipped,
                          bool *setIsSvg) const;
    void applyImage();
    void loadingFinished();

private:
    MD::Image *m_i = nullptr;
    QSharedPointer<QFutureWatcher<NetRes>> m_watcher;
    NetRes m_data;
    QImage m_img;
    QImage m_scaled;
    QString m_wd;
}; // class Image

} /* namespace MdEditor */
