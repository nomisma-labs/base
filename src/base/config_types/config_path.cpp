// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

module;

#include <base/util/detail/resolve_home_prefix.h>

module nom.config_types;

import std;

namespace nom
{
    config_path::config_path(std::string value) : path(detail::resolve_home_prefix(std::move(value)))
    {
    }
} // namespace nom
