// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/library_view.hpp"
#include <iostream>

using namespace hui::concepts;

int main()
{
    int failures = 0;
    const auto check = [&](bool ok, const char *name)
    {
        std::cout << (ok ? "PASS " : "FAIL ") << name << '\n';
        failures += !ok;
    };
    check(game_platform("CUSA12345") == Platform::ps4, "CUSA game is PS4");
    check(game_platform("PPSA12345") == Platform::ps5, "PPSA game is PS5");
    check(game_platform("") == Platform::unknown, "Missing metadata is unknown");
    check(game_platform("LAPY62737") == Platform::unknown, "Other title prefixes stay unlabeled");
    check(game_platform("PPSA12X45") == Platform::unknown, "Reject malformed metadata");
    check(game_platform("CUSA123456") == Platform::unknown, "Reject overlong title ID");
    check(std::string_view(platform_badge(Platform::ps4)) == "PS4", "PS4 label");
    check(std::string_view(platform_badge(Platform::ps5)) == "PS5", "PS5 label");
    check(std::string_view(platform_badge(Platform::unknown)).empty(), "No unknown label");
    check(contains_ascii_casefolded("Gimmick! 2", "mick! 2"), "Partial title search");
    check(contains_ascii_casefolded("Ghost of Yōtei", "YōTEI"), "Preserve UTF-8 when matching titles");
    check(contains_ascii_casefolded("PPSA12345", "ppsa"), "Case-insensitive title ID");
    check(!contains_ascii_casefolded("PPSA12345", "CUSA"), "Different title ID does not match");
    check(contains_ascii_casefolded("", ""), "Empty query matches");
    check(unreserved_bytes(500, 200) == 300, "Reserve queued bytes");
    check(unreserved_bytes(500, 500) == 0, "Exact reservation leaves zero bytes");
    check(unreserved_bytes(200, 500) == 0, "No unsigned underflow");
    return failures != 0;
}
