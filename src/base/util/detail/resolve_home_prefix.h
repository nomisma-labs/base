// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#pragma once

#include <cstdlib>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#ifndef _WIN32
#include <cerrno>
#include <pwd.h>
#include <unistd.h>
#endif

namespace nom::detail
{
    inline std::optional<std::string> get_home_dir(const std::string& user)
    {
#ifdef _WIN32
        if (const char* home = std::getenv("USERPROFILE"); user.empty() && home)
            return home;
        return std::nullopt;
#else
        if (const char* home = std::getenv("HOME"); user.empty() && home)
            return home;

        std::vector<char> buffer(1024);
        passwd entry{};
        passwd* result{};
        for (;;)
        {
            const int status = user.empty() ? ::getpwuid_r(::getuid(), &entry, buffer.data(), buffer.size(), &result)
                                            : ::getpwnam_r(user.c_str(), &entry, buffer.data(), buffer.size(), &result);
            if (status == 0 && result && result->pw_dir)
                return result->pw_dir;
            if (status != ERANGE)
                return std::nullopt;
            buffer.resize(buffer.size() * 2);
        }
#endif
    }

    inline std::string resolve_home_prefix(std::string path)
    {
        if (!path.starts_with('~'))
            return path;
        const auto prefix = std::string_view(path).substr(0, path.find('/'));
        if (prefix.contains('\0'))
            return path;
        if (const auto home = get_home_dir(std::string(prefix.substr(1))))
            path.replace(0, prefix.size(), *home);
        return path;
    }
} // namespace nom::detail
