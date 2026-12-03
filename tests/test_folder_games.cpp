// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/folder_games.hpp"
#include <cstdlib>
#include <iostream>
#include <map>
using namespace hui::concepts;
namespace
{
int checks;
void check(bool ok, const char *name)
{
    ++checks;
    if (!ok)
    {
        std::cerr << "FAIL: " << name << '\n';
        std::exit(1);
    }
}
struct Entry
{
    std::string name;
    bool folder = false;
};
} // namespace
int main()
{
    const std::string lost = "PS5/notpkg/PPSA18690-app0_Lost_Ruins";
    std::map<std::string, std::vector<Entry>> tree{
        {"PS5", {{"notpkg", true}, {"Games", true}}},
        {"PS5/Games", {{"Huge.pkg"}, {"Other.pkg"}}},
        {"PS5/notpkg", {{"PPSA18690-app0_Lost_Ruins", true}, {"Sibling", true}}},
        {lost, {{"sce_sys", true}, {"eboot.bin"}, {"patch", true}}},
        {"PS5/notpkg/Sibling", {{"SCE_SYS", true}, {"eboot.bin"}}},
        {lost + "/patch", {{"sce_sys", true}}}};
    int listed = 0;
    auto list = [&](const std::string &path, std::vector<Entry> *inside) {
        ++listed;
        const auto found = tree.find(path);
        if (found == tree.end())
            return false;
        *inside = found->second;
        return true;
    };
    auto roots =
        discover_folder_games(std::vector<Entry>{{"PS5", true}}, list, [] { return false; });
    check(!roots.incomplete && !roots.cancelled && roots.roots.size() == 2,
          "every actual game discovered");
    check(roots.roots[0].path == lost, "Lost Ruins identity is its own root");
    check(roots.roots[0].file.name == lost, "cache candidate uses actual folder path");
    check(roots.roots[1].path == "PS5/notpkg/Sibling", "sibling game is independent");
    check(listed == 5, "do not descend into game assets or nested patch metadata");
    check(folder_game_root(lost + "/sce_sys", "PS5") == lost,
          "size and copy root exclude collection");
    check(folder_game_copy_name(lost + "/sce_sys", "PS5") == "PPSA18690-app0_Lost_Ruins",
          "copy destination is a safe basename");
    check(folder_game_root("", "Game") == "Game", "legacy missing metadata fallback");
    check(folder_game_root("sce_sys", "Game").empty(),
          "share-root metadata is not mapped to another folder");
    check(folder_contains_game("PS5", lost), "collection membership recognized");
    check(!folder_contains_game("PS5", "PS50/Another"), "prefix lookalike is not a child");
    check(folder_contains_game(lost, lost), "direct game recognized");
    roots = discover_folder_games(std::vector<Entry>{{"PS5", true}}, list, [] { return false; }, 2);
    check(roots.incomplete, "depth limit visible");
    roots =
        discover_folder_games(std::vector<Entry>{{"PS5", true}}, list, [] { return false; }, 12, 2);
    check(roots.incomplete, "folder limit visible");
    roots =
        discover_folder_games(std::vector<Entry>{{"Missing", true}}, list, [] { return false; });
    check(roots.incomplete && roots.roots.empty(), "unreadable folders not fabricated as games");
    roots = discover_folder_games(std::vector<Entry>{{"PS5", true}}, list, [] { return true; });
    check(roots.cancelled, "cancelled scan stops");
    roots = discover_folder_games(std::vector<Entry>{{".hidden", true}, {"sce_sys", true}}, list,
                                  [] { return false; });
    check(roots.roots.empty() && !roots.incomplete, "hidden and metadata directories excluded");
    std::cout << checks << " folder-game checks passed\n";
}
