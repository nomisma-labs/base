// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

module;

#include "detail/resolve_home_prefix.h"

module nom.util;

import std;

namespace nom
{
    std::string resolve_home_prefix(std::string path)
    {
        return detail::resolve_home_prefix(std::move(path));
    }
} // namespace nom
