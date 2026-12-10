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

Yaml::Yaml(MD::YAMLHeader *y,
           QWidget *parent)
    : BlockBase(parent)
    , m_y(y)
{
}

Yaml::~Yaml() = default;

} /* namespace MdEditor */
