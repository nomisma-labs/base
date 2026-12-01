// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

module;

#include <boost/iostreams/device/file.hpp>
#include <boost/iostreams/filter/gzip.hpp>
#include <boost/iostreams/filtering_stream.hpp>

module nom.util;

import std;

namespace nom
{
    template <typename File> File open_file(const std::filesystem::path& path)
    {
        File file(path.string(), std::ios::binary);
        if (!file.is_open())
            throw std::ios_base::failure("Cannot open file: " + path.string());
        return file;
    }

    read_fstream::read_fstream(const std::filesystem::path& path)
    {
        const std::filesystem::path filename(resolve_home_prefix(path.string()));
        if (filename.empty())
            return;
        if (filename.string().ends_with(".gz"))
        {
            auto input = std::make_unique<boost::iostreams::filtering_istream>();
            input->push(boost::iostreams::gzip_decompressor{});
            input->push(open_file<boost::iostreams::file_source>(filename));
            file_ = std::move(input);
        }
        else
            file_ = std::make_unique<std::ifstream>(open_file<std::ifstream>(filename));
        stream_ = file_.get();
    }

    read_fstream::read_fstream(read_fstream&& other) noexcept
        : file_(std::move(other.file_)), stream_(std::exchange(other.stream_, &std::cin))
    {
    }

    read_fstream& read_fstream::operator=(read_fstream&& other) noexcept
    {
        file_ = std::move(other.file_);
        stream_ = std::exchange(other.stream_, &std::cin);
        return *this;
    }

    write_fstream::write_fstream(const std::filesystem::path& path)
    {
        const std::filesystem::path filename(resolve_home_prefix(path.string()));
        if (filename.empty())
            return;
        if (filename.has_parent_path())
            std::filesystem::create_directories(filename.parent_path());
        if (filename.string().ends_with(".gz"))
        {
            auto output = std::make_unique<boost::iostreams::filtering_ostream>();
            output->push(boost::iostreams::gzip_compressor{});
            output->push(open_file<boost::iostreams::file_sink>(filename));
            file_ = std::move(output);
        }
        else
            file_ = std::make_unique<std::ofstream>(open_file<std::ofstream>(filename));
        stream_ = file_.get();
    }

    write_fstream::write_fstream(write_fstream&& other) noexcept
        : file_(std::move(other.file_)), stream_(std::exchange(other.stream_, &std::cout))
    {
    }

    write_fstream& write_fstream::operator=(write_fstream&& other) noexcept
    {
        file_ = std::move(other.file_);
        stream_ = std::exchange(other.stream_, &std::cout);
        return *this;
    }
} // namespace nom
