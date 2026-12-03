#pragma once

#include <array>
#include <string>
#include <string_view>

namespace Slic3r { namespace LocalNetworkPolicy {

// Strict numeric parsing avoids DNS lookups, rebinding, octal/hex addresses,
// IPv4 abbreviation, userinfo, and hostname suffix tricks.
inline bool is_private_ipv4(std::string_view host)
{
    std::array<unsigned, 4> octets{};
    std::size_t offset = 0;
    for (unsigned index = 0; index < 4; ++index) {
        const auto start = offset;
        unsigned value = 0;
        while (offset < host.size() && host[offset] >= '0' && host[offset] <= '9') {
            value = value * 10 + unsigned(host[offset++] - '0');
            if (value > 255 || offset - start > 3) return false;
        }
        if (offset == start || (offset - start > 1 && host[start] == '0')) return false;
        octets[index] = value;
        if (index < 3) {
            if (offset >= host.size() || host[offset++] != '.') return false;
        } else if (offset != host.size()) return false;
    }
    return octets[0] == 10 || octets[0] == 127 ||
           (octets[0] == 172 && octets[1] >= 16 && octets[1] <= 31) ||
           (octets[0] == 192 && octets[1] == 168);
}

inline bool is_local_host(std::string_view host)
{
    return is_private_ipv4(host) || host == "::1";
}

inline bool is_local_http_url(std::string_view url)
{
    for (const unsigned char c : url) {
        if (c <= 32 || c >= 127 || c == '\\') return false;
    }
    std::size_t start;
    if (url.substr(0, 7) == "http://") start = 7;
    else if (url.substr(0, 8) == "https://") start = 8;
    else return false;

    const auto end = url.find_first_of("/?#", start);
    auto authority = url.substr(start, end == std::string_view::npos ? end : end - start);
    if (authority.empty() || authority.find_first_of("@%") != std::string_view::npos) return false;

    std::string_view host, port;
    bool has_port = false;
    if (authority.front() == '[') {
        const auto close = authority.find(']');
        if (close == std::string_view::npos) return false;
        host = authority.substr(1, close - 1);
        if (host != "::1") return false;
        if (close + 1 < authority.size()) {
            if (authority[close + 1] != ':') return false;
            has_port = true;
            port = authority.substr(close + 2);
        }
    } else {
        const auto colon = authority.find(':');
        host = authority.substr(0, colon);
        if (!is_private_ipv4(host)) return false;
        if (colon != std::string_view::npos) {
            has_port = true;
            port = authority.substr(colon + 1);
        }
    }
    if (has_port) {
        if (port.empty() || port.size() > 5) return false;
        unsigned value = 0;
        for (const char c : port) {
            if (c < '0' || c > '9') return false;
            value = value * 10 + unsigned(c - '0');
        }
        if (value == 0 || value > 65535) return false;
    }
    return true;
}

inline std::string normalize_local_web_url(std::string_view url)
{
    // wxWidgets callers supply native Windows drive paths as well as URLs.
    if (url.size() >= 3 &&
        ((url[0] >= 'a' && url[0] <= 'z') || (url[0] >= 'A' && url[0] <= 'Z')) &&
        url[1] == ':' && url[2] == '/')
        return std::string("file:///") + std::string(url);
    return std::string(url);
}

inline bool is_local_web_url(std::string_view url)
{
    if (url == "about:blank" || url.empty()) return true;
    if (url.substr(0, 5) == "data:" || url.substr(0, 5) == "blob:" ||
        url.substr(0, 7) == "memory:" || url.substr(0, 4) == "bbl:" ||
        url.substr(0, 5) == "wxfs:") return true;
    if (url.substr(0, 7) == "file://") {
        auto path = url.substr(7);
        if (!path.empty() && path.front() == '/') path.remove_prefix(1);
        return path.size() >= 3 &&
            ((path[0] >= 'a' && path[0] <= 'z') || (path[0] >= 'A' && path[0] <= 'Z')) &&
            path[1] == ':' && path[2] == '/' && path.find('\\') == std::string_view::npos;
    }
    if (url.substr(0, 5) == "ws://")
        return is_local_http_url(std::string("http://") + std::string(url.substr(5)));
    if (url.substr(0, 6) == "wss://")
        return is_local_http_url(std::string("https://") + std::string(url.substr(6)));
    return is_local_http_url(url);
}
} } // namespace Slic3r::LocalNetworkPolicy
