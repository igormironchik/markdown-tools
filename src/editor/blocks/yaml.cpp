/*
    SPDX-FileCopyrightText: 2026 Igor Mironchik <igor.mironchik@gmail.com>
    SPDX-License-Identifier: GPL-3.0-or-later
*/

// md-editor include.
#include "yaml.h"

namespace MdEditor
{

//
// Yaml
//

Yaml::Yaml(const Settings &s,
           MD::YAMLHeader *y,
           QWidget *parent,
           QThread *thread)
    : BlockBase(s,
                parent,
                thread)
    , m_y(y)
{
}

Yaml::~Yaml() = default;

} /* namespace MdEditor */
