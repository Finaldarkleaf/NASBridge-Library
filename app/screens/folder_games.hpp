// NASBridge - find each extracted game's actual root, not its collection folder.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cctype>
#include <string>
#include <vector>
namespace hui::concepts
{
inline std::string folder_game_root(const std::string &sce_sys, const std::string &entry)
{
    if (sce_sys.empty())
        return entry;
    const auto slash = sce_sys.rfind('/');
    return slash == std::string::npos ? "" : sce_sys.substr(0, slash);
}
inline std::string folder_game_copy_name(const std::string &sce_sys, const std::string &entry)
{
    const std::string root = folder_game_root(sce_sys, entry);
    const auto slash = root.rfind('/');
    return slash == std::string::npos ? root : root.substr(slash + 1);
}
inline bool folder_contains_game(const std::string &folder, const std::string &root)
{
    return root == folder || root.compare(0, folder.size() + 1, folder + "/") == 0;
}
template <typename Entry> struct FolderGameRoot
{
    std::string path;
    Entry file;
};
template <typename Entry> struct FolderGameDiscovery
{
    std::vector<FolderGameRoot<Entry>> roots;
    bool incomplete = false;
    bool cancelled = false;
};
template <typename Entry, typename List, typename Stop>
FolderGameDiscovery<Entry> discover_folder_games(const std::vector<Entry> &top, List list,
                                                 Stop stop, int max_depth = 12,
                                                 std::size_t max_folders = 4096)
{
    FolderGameDiscovery<Entry> result;
    struct Folder
    {
        std::string path;
        Entry file;
        int depth;
    };
    std::vector<Folder> pending;
    const auto enqueue = [&](const std::string &parent, const std::vector<Entry> &entries,
                             int depth) {
        for (const Entry &file : entries)
        {
            if (!file.folder || file.name.empty() || file.name[0] == '.')
                continue;
            std::string low = file.name;
            for (char &c : low)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (low == "sce_sys")
                continue;
            if (depth > max_depth || pending.size() + 1 >= max_folders)
            {
                result.incomplete = true;
                continue;
            }
            pending.push_back({parent.empty() ? file.name : parent + "/" + file.name, file, depth});
        }
    };
    enqueue("", top, 1);
    for (std::size_t next = 0; next < pending.size(); ++next)
    {
        if (stop())
        {
            result.cancelled = true;
            return result;
        }
        const Folder folder = pending[next];
        std::vector<Entry> inside;
        if (!list(folder.path, &inside))
        {
            result.incomplete = true;
            continue;
        }
        bool game = false;
        for (const Entry &file : inside)
        {
            std::string low = file.name;
            for (char &c : low)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (file.folder && low == "sce_sys")
            {
                game = true;
                break;
            }
        }
        if (game)
        {
            Entry file = folder.file;
            file.name = folder.path;
            result.roots.push_back({folder.path, file});
            // Nested patch/backport/DLC metadata is not a separate base game.
        }
        else
            enqueue(folder.path, inside, folder.depth + 1);
    }
    return result;
}
} // namespace hui::concepts
