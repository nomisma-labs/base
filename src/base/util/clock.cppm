// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

export module nom.util:clock;

import std;

export namespace nom
{
    struct clock
    {
        using duration = std::chrono::microseconds;
        using time_point = std::chrono::sys_time<duration>;
        using hour_point = std::chrono::sys_time<std::chrono::hours>;
        using timestamp = duration::rep; // Signed microseconds since the Unix epoch.

        static time_point now() noexcept
        {
            return std::chrono::floor<duration>(std::chrono::system_clock::now());
        }

        static constexpr timestamp ts(time_point time = now()) noexcept
        {
            return time.time_since_epoch().count();
        }

        static constexpr time_point from_ts(timestamp value) noexcept
        {
            return time_point{duration{value}};
        }

        static constexpr std::int64_t unix_seconds(time_point time = now()) noexcept
        {
            return std::chrono::floor<std::chrono::seconds>(time).time_since_epoch().count();
        }

        static constexpr std::int64_t unix_milliseconds(time_point time = now()) noexcept
        {
            return std::chrono::floor<std::chrono::milliseconds>(time).time_since_epoch().count();
        }

        static constexpr hour_point hour_start(time_point time) noexcept
        {
            return std::chrono::floor<std::chrono::hours>(time);
        }

        // UTC log format: YYYY-MM-DD HH:MM:SS.ffffffZ, with years 0000 through 9999.
        static std::string format_utc(time_point time)
        {
            using namespace std::chrono;
            if (time < sys_days{year{0} / January / 1} || time >= sys_days{year{10000} / January / 1})
                throw std::out_of_range("UTC log timestamps require a four-digit year");
            return std::format("{:%F %T}Z", time);
        }

        static std::optional<time_point> parse_utc(std::string_view text)
        {
            constexpr std::string_view pattern = "####-##-## ##:##:##.######Z";
            if (!std::ranges::equal(text,
                                    pattern,
                                    [](char ch, char field)
                                    { return field == '#' ? ch >= '0' && ch <= '9' : ch == field; }))
                return std::nullopt;

            std::ispanstream input{text};
            input.imbue(std::locale::classic());
            time_point time;
            if (!std::chrono::from_stream(input, "%F %TZ", time))
                return std::nullopt;
            return time;
        }
    };
} // namespace nom
