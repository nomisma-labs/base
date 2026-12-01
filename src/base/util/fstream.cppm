// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

export module nom.util:fstream;

import std;

export namespace nom
{
    // An empty path selects stdin. A .gz suffix selects gzip decompression.
    class read_fstream
    {
    public:
        explicit read_fstream(const std::filesystem::path& path = {});
        ~read_fstream() = default;

        read_fstream(const read_fstream&) = delete;
        read_fstream& operator=(const read_fstream&) = delete;
        read_fstream(read_fstream&& other) noexcept;
        read_fstream& operator=(read_fstream&& other) noexcept;

        std::istream& stream() const noexcept
        {
            return *stream_;
        }
        operator std::istream*() const noexcept
        {
            return stream_;
        }

    private:
        std::unique_ptr<std::istream> file_;
        std::istream* stream_{&std::cin};
    };

    // An empty path selects stdout. Named files are truncated and .gz files are compressed.
    class write_fstream
    {
    public:
        explicit write_fstream(const std::filesystem::path& path = {});
        ~write_fstream() = default;

        write_fstream(const write_fstream&) = delete;
        write_fstream& operator=(const write_fstream&) = delete;
        write_fstream(write_fstream&& other) noexcept;
        write_fstream& operator=(write_fstream&& other) noexcept;

        std::ostream& stream() const noexcept
        {
            return *stream_;
        }
        operator std::ostream*() const noexcept
        {
            return stream_;
        }

    private:
        std::unique_ptr<std::ostream> file_;
        std::ostream* stream_{&std::cout};
    };
} // namespace nom
