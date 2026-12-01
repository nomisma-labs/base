// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

export module nom.util:url;

import std;

export namespace nom
{
    class url
    {
    public:
        explicit url(std::string_view text);
        // URI host spelling (IPv6 may be unbracketed), numeric port, encoded origin-form target.
        url(std::string_view scheme, std::string_view host, std::uint16_t port, std::string_view target);

        const std::string& scheme() const noexcept
        {
            return scheme_;
        }

        // Decoded resolver host; IPv6 addresses have no surrounding brackets.
        const std::string& host() const noexcept
        {
            return host_;
        }

        // TCP port in 1..65535; an absent or empty URI port defaults to 443.
        std::uint16_t port() const noexcept
        {
            return port_;
        }

        // HTTP origin-form: encoded path and optional query, never a fragment.
        const std::string& target() const noexcept
        {
            return target_;
        }

    private:
        void validate_host() const;

        std::string scheme_;
        std::string host_;
        std::uint16_t port_;
        std::string target_;
    };

    std::ostream& operator<<(std::ostream& output, const url& value);
} // namespace nom
