// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <algorithm>
#include <cstdint>
#include <string_view>

namespace hui::concepts
{
enum class Platform { unknown, ps4, ps5 };

inline constexpr Platform game_platform(std::string_view id)
{
    if (id.size() != 9) return Platform::unknown;
    for (char c : id.substr(4))
        if (c < '0' || c > '9') return Platform::unknown;
    if (id.substr(0, 4) == "CUSA") return Platform::ps4;
    if (id.substr(0, 4) == "PPSA") return Platform::ps5;
    return Platform::unknown;
}

inline constexpr const char *platform_badge(Platform platform)
{
    return platform == Platform::ps4 ? "PS4" : platform == Platform::ps5 ? "PS5" : "";
}

inline constexpr bool contains_ascii_casefolded(std::string_view field, std::string_view query)
{
    const auto fold = [](char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; };
    return query.empty() ||
           std::search(field.begin(), field.end(), query.begin(), query.end(),
                       [&](char a, char b) { return fold(a) == fold(b); }) != field.end();
}

inline constexpr std::uint64_t unreserved_bytes(std::uint64_t free, std::uint64_t reserved)
{
    return free > reserved ? free - reserved : 0;
}
} // namespace hui::concepts
