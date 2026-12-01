// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <catch2/catch_test_macros.hpp>

import std;
import nom.util;

namespace
{
    struct temporary_directory
    {
        std::filesystem::path path = std::filesystem::temp_directory_path() /
                                     std::format("nom_fstream_test_{}_{}",
                                                 std::chrono::steady_clock::now().time_since_epoch().count(),
                                                 std::random_device{}());

        ~temporary_directory()
        {
            std::error_code error;
            std::filesystem::remove_all(path, error);
        }
    };

    std::string read_bytes(std::istream& stream)
    {
        return {std::istreambuf_iterator<char>{stream}, std::istreambuf_iterator<char>{}};
    }
} // namespace

static_assert(!std::is_copy_constructible_v<nom::read_fstream> && !std::is_copy_assignable_v<nom::read_fstream>);
static_assert(!std::is_copy_constructible_v<nom::write_fstream> && !std::is_copy_assignable_v<nom::write_fstream>);

TEST_CASE("An empty path selects the standard stream")
{
    nom::read_fstream input;
    nom::write_fstream output;
    std::istream* input_pointer = input;
    std::ostream* output_pointer = output;

    REQUIRE(&input.stream() == &std::cin);
    REQUIRE(input_pointer == &std::cin);
    REQUIRE(&output.stream() == &std::cout);
    REQUIRE(output_pointer == &std::cout);
}

TEST_CASE_METHOD(temporary_directory, "Plain and gzip files replace their contents and preserve binary data")
{
    std::filesystem::path file;
    SECTION("Plain file")
    {
        file = path / "nested" / "data";
    }
    SECTION("Gzip file")
    {
        file = path / "nested" / "data.gz";
    }

    const std::string payload{"a\0\r\n\xff", 5};
    const auto previous_file = path / "previous.gz";
    {
        nom::write_fstream output{file};
        output.stream() << "original contents";
    }
    {
        nom::write_fstream output{file};
        std::ostream* original = output;
        auto moved = std::move(output);
        REQUIRE(&output.stream() == &std::cout);
        REQUIRE(&moved.stream() == original);
        moved.stream().put(payload.front());

        nom::write_fstream target{previous_file};
        target.stream() << "previous";
        target = std::move(moved);
        REQUIRE(&moved.stream() == &std::cout);
        REQUIRE(&target.stream() == original);
        nom::read_fstream previous{previous_file};
        REQUIRE(read_bytes(previous.stream()) == "previous");
        target.stream() << payload.substr(1);
    }

    std::ifstream raw{file, std::ios::binary};
    REQUIRE(raw.is_open());
    const auto bytes = read_bytes(raw);
    if (file.extension() == ".gz")
        REQUIRE(bytes.starts_with("\x1f\x8b"));
    else
        REQUIRE(bytes == payload);

    auto source = std::make_optional<nom::read_fstream>(file);
    std::istream* original = *source;
    auto moved = std::move(*source);
    REQUIRE(&source->stream() == &std::cin);
    REQUIRE(&moved.stream() == original);
    source.reset();
    REQUIRE(moved.stream().get() == 'a');

    nom::read_fstream target{previous_file};
    target = std::move(moved);
    REQUIRE(&moved.stream() == &std::cin);
    REQUIRE(&target.stream() == original);
    REQUIRE(read_bytes(target.stream()) == payload.substr(1));
}

TEST_CASE_METHOD(temporary_directory, "Destroying an unused gzip writer produces a complete empty gzip member")
{
    const auto file = path / "empty.gz";
    {
        nom::write_fstream output{file};
    }

    std::ifstream raw{file, std::ios::binary};
    const auto bytes = read_bytes(raw);
    REQUIRE(bytes.size() >= 20);
    REQUIRE(bytes.starts_with("\x1f\x8b"));
    REQUIRE(bytes.ends_with(std::string(8, '\0')));

    nom::read_fstream input{file};
    REQUIRE(input.stream().peek() == std::char_traits<char>::eof());
    REQUIRE_FALSE(input.stream().bad());
}

TEST_CASE_METHOD(temporary_directory, "Opening an unavailable file reports a failure")
{
    REQUIRE_THROWS(nom::read_fstream{path / "missing"});
    const auto file = path / "regular";
    {
        nom::write_fstream output{file};
    }
    REQUIRE_THROWS(nom::write_fstream{file / "child"});
}
