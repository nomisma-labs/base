// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <catch2/catch_test_macros.hpp>

import std;
import nom.util;

TEST_CASE("Clock timestamps count Unix microseconds")
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    constexpr auto epoch = sys_days{1970y / January / 1};
    STATIC_REQUIRE(nom::clock::ts(epoch) == 0);
    STATIC_REQUIRE(nom::clock::from_ts(-1) == epoch - 1us);
    STATIC_REQUIRE(nom::clock::ts(epoch + 1s + 23us) == 1'000'023);
    STATIC_REQUIRE(nom::clock::unix_seconds(epoch + 1s + 234567us) == 1);
    STATIC_REQUIRE(nom::clock::unix_milliseconds(epoch + 1s + 234567us) == 1234);
    STATIC_REQUIRE(nom::clock::unix_seconds(epoch - 1us) == -1);
    STATIC_REQUIRE(nom::clock::unix_milliseconds(epoch - 1us) == -1);
    STATIC_REQUIRE(nom::clock::hour_start(epoch - 1us) == epoch - 1h);

    const auto before = floor<microseconds>(system_clock::now());
    const auto current = nom::clock::now();
    const auto stamp = nom::clock::ts();
    const auto after = floor<microseconds>(system_clock::now());
    const auto [first, last] = std::minmax(before, after);
    CHECK((first <= current && current <= last));
    CHECK((nom::clock::ts(first) <= stamp && stamp <= nom::clock::ts(last)));
}

TEST_CASE("Clock UTC text round-trips at microsecond precision")
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    const auto check = [](nom::clock::time_point time, std::string_view text)
    {
        CHECK(nom::clock::format_utc(time) == text);
        CHECK(nom::clock::parse_utc(text) == time);
    };
    check(sys_days{2026y / November / 30} + 15h + 52min + 47s + 916264us, "2026-11-30 15:52:47.916264Z");
    check(sys_days{2000y / February / 29} + 1us, "2000-02-29 00:00:00.000001Z");
    check(nom::clock::from_ts(-1), "1969-12-31 23:59:59.999999Z");
    check(nom::clock::from_ts(0), "1970-01-01 00:00:00.000000Z");
    check(sys_days{0y / January / 1}, "0000-01-01 00:00:00.000000Z");
    check(sys_days{10000y / January / 1} - 1us, "9999-12-31 23:59:59.999999Z");
    CHECK_THROWS_AS(nom::clock::format_utc(nom::clock::time_point::min()), std::out_of_range);
    CHECK_THROWS_AS(nom::clock::format_utc(nom::clock::time_point::max()), std::out_of_range);
}

TEST_CASE("Clock rejects invalid dates and malformed UTC log timestamps")
{
    for (const auto* text : {"2026-02-29 00:00:00.000000Z",
                             "2026-11-30 24:00:00.000000Z",
                             "2026-11-30 15:52:60.000000Z",
                             "2026-11-30T15:52:47.916264Z",
                             "2026-11-30 15:52:47.916Z",
                             "2026-11-30 15:52:47.916264",
                             "2026-11-30 15:52:47.916264Z "})
    {
        CAPTURE(text);
        CHECK_FALSE(nom::clock::parse_utc(text).has_value());
    }
}
