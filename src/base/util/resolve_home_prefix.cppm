// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

export module nom.util:resolve_home_prefix;

import std;

export namespace nom
{
    // Expand a leading home directory and preserve the spelling of the remaining path.
    std::string resolve_home_prefix(std::string path);
} // namespace nom
