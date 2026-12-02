// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <catch2/catch_test_macros.hpp>

#ifndef _WIN32
#include <pwd.h>
#include <unistd.h>
#endif

import std;
import nom.config_types;
import nom.util;

static_assert(nom::is_config_value<nom::cfg_path>);

TEST_CASE("Configuration paths preserve the spelling of ordinary strings")
{
    const std::string spelling = "./capture//books/../trades.gz";
    REQUIRE(nom::cfg_path{}.path.empty());
    const nom::cfg_path path{spelling};
    const std::string& value = path;
    REQUIRE(value == spelling);

    std::ostringstream output;
    output << path;
    REQUIRE(output.str() == spelling);
}

TEST_CASE("A leading home prefix expands without changing the rest of the path")
{
#ifdef _WIN32
    const auto* home = std::getenv("USERPROFILE");
#else
    const auto* home = std::getenv("HOME");
    if (!home)
    {
        const auto* account = ::getpwuid(::getuid());
        home = account ? account->pw_dir : nullptr;
    }
#endif
    const std::string prefix = home ? home : "~";
    REQUIRE(nom::cfg_path{"~"}.path == prefix);
    const std::string spelling = "~//capture/../trades/";
    const auto expected = prefix + "//capture/../trades/";
    const nom::cfg_path path{spelling};
    const std::string& value = path;
    REQUIRE(value == expected);

    REQUIRE(nom::resolve_home_prefix(spelling) == expected);
}

#ifndef _WIN32
TEST_CASE("A named user's home comes from the account database")
{
    const auto* account = ::getpwnam("root");
    if (!account || !account->pw_dir)
        SKIP("No root account in the account database");
    const auto expected = std::string(account->pw_dir) + "/data";
    const nom::cfg_path path{"~root/data"};
    const std::string& value = path;
    REQUIRE(value == expected);

    const auto invalid = std::string("~root") + '\0' + "unknown/data";
    REQUIRE(nom::cfg_path{invalid}.path == invalid);
}
#endif

TEST_CASE("An unknown home prefix keeps its spelling")
{
    const std::string spelling = "~no-such-nomisma-test-account/capture";
    REQUIRE(nom::resolve_home_prefix(spelling) == spelling);
}
