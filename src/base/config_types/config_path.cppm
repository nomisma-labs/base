// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

export module nom.config_types:config_path;

import std;

export namespace nom
{
    struct config_path
    {
        std::string path;

        config_path() = default;
        config_path(std::string value);

        operator const std::string&() const noexcept
        {
            return path;
        }

        friend std::ostream& operator<<(std::ostream& output, const config_path& value)
        {
            return output << value.path;
        }

        friend std::true_type nom_config_type(config_path*)
        {
            return {};
        }
    };
} // namespace nom
