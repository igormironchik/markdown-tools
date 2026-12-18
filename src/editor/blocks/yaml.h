/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

#pragma once

// md-editor include.
#include "blockbase.h"

namespace MD
{

class YAMLHeader;
}

namespace MdEditor
{

//
// Yaml
//

//! Yaml.
class Yaml : public BlockBase
{
    Q_OBJECT

public:
    Yaml(const Settings &s,
         MD::YAMLHeader *y,
         QWidget *parent,
         QThread *thread);
    ~Yaml() override;

private:
    Q_DISABLE_COPY(Yaml)

    MD::YAMLHeader *m_y = nullptr;
}; // class Yaml

} /* namespace MdEditor */
