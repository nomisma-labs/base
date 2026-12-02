// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

module;

#include <base/util/detail/resolve_home_prefix.h>

export module nom.config_types:cfg_path;

import std;

export namespace nom
{
    struct cfg_path
    {
        std::string path;

        cfg_path() = default;
        cfg_path(std::string value) : path(detail::resolve_home_prefix(std::move(value)))
        {
        }

        operator const std::string&() const noexcept
        {
            return path;
        }

        friend std::ostream& operator<<(std::ostream& output, const cfg_path& value)
        {
            return output << value.path;
        }

        friend std::true_type nom_config_type(cfg_path*)
        {
            return {};
        }
    };
} // namespace nom
