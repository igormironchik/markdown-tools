/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "link.h"

namespace MD
{

class Image;

}

namespace MdEditor
{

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
          QThread *thread);
    ~Image() override;

private:
    QByteArray loadImage(MD::Image *item,
                         bool *isSvg) const;
    QByteArray missingImage() const;
    QByteArray localImage(const QString &fileName, bool svg, bool zipped, bool *setIsSvg) const;

private:
    Q_DISABLE_COPY(Image)

    MD::Image *m_i = nullptr;
}; // class Image

} /* namespace MdEditor */
