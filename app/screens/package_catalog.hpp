// NASBridge - Conservative package relationships and version ordering.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "pkg_type.hpp"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>

namespace hui::concepts
{
inline bool package_path(const std::string &name)
{
    if (name.size() < 4)
        return false;
    std::string suffix = name.substr(name.size() - 4);
    for (char &c : suffix)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return suffix == ".pkg";
}

template <typename Entry> struct PackageFile
{
    std::string path;
    Entry file;
};
template <typename Entry> struct PackageDiscovery
{
    std::vector<PackageFile<Entry>> files;
    bool incomplete = false;
    bool cancelled = false;
};

// Shared by the library and connection count. Bounded breadth-first traversal;
// listing failures and limits are reported instead of silently claiming success.
template <typename Entry, typename List, typename Stop, typename Progress>
PackageDiscovery<Entry> discover_packages(const std::vector<Entry> &top, List list, Stop stop,
                                          Progress progress, int max_depth = 12,
                                          std::size_t max_folders = 4096)
{
    PackageDiscovery<Entry> result;
    struct Folder
    {
        std::string path;
        int depth;
    };
    std::vector<Folder> folders{{"", 0}};
    for (std::size_t f = 0; f < folders.size(); ++f)
    {
        if (stop())
        {
            result.cancelled = true;
            return result;
        }
        const Folder folder = folders[f];
        std::vector<Entry> inside;
        if (folder.path.empty())
            inside = top;
        else if (!list(folder.path, &inside))
        {
            result.incomplete = true;
            continue;
        }
        progress(static_cast<int>(f), static_cast<int>(folders.size()), folder.path);
        for (const Entry &file : inside)
        {
            if (stop())
            {
                result.cancelled = true;
                return result;
            }
            if (file.name.empty() || file.name[0] == '.')
                continue;
            const std::string path =
                folder.path.empty() ? file.name : folder.path + "/" + file.name;
            if (file.folder)
            {
                std::string name = file.name;
                for (char &c : name)
                    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                if (name == "sce_sys")
                    continue;
                if (folder.depth < max_depth && folders.size() < max_folders)
                    folders.push_back({path, folder.depth + 1});
                else
                    result.incomplete = true;
            }
            else if (package_path(file.name))
                result.files.push_back({path, file});
        }
    }
    return result;
}

inline std::string package_queue_name(const std::string &path)
{
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : path)
    {
        hash ^= c;
        hash *= 1099511628211ull;
    }
    return "nasbridge-" + std::to_string(hash) + ".pkg";
}
inline bool package_addition(const std::string &category)
{
    return category.compare(0, 2, "gp") == 0 || category.compare(0, 2, "ac") == 0 ||
           category.compare(0, 2, "al") == 0;
}

inline bool package_dlc(const std::string &category)
{
    return category.compare(0, 2, "ac") == 0 || category.compare(0, 2, "al") == 0;
}

// Numeric components: 01.010.000 is newer than 01.009.000.
inline bool package_version_less(const std::string &a, const std::string &b)
{
    std::size_t i = 0, j = 0;
    while (i < a.size() || j < b.size())
    {
        while (i < a.size() && !std::isdigit(static_cast<unsigned char>(a[i])))
            ++i;
        while (j < b.size() && !std::isdigit(static_cast<unsigned char>(b[j])))
            ++j;
        std::size_t ai = i, bj = j;
        while (i < a.size() && std::isdigit(static_cast<unsigned char>(a[i])))
            ++i;
        while (j < b.size() && std::isdigit(static_cast<unsigned char>(b[j])))
            ++j;
        while (ai < i && a[ai] == '0')
            ++ai;
        while (bj < j && b[bj] == '0')
            ++bj;
        if (i - ai != j - bj)
            return i - ai < j - bj;
        const int cmp = a.compare(ai, i - ai, b, bj, j - bj);
        if (cmp != 0)
            return cmp < 0;
    }
    return false;
}

// Package is any record with category, title_id, content_id and entry.
// Unknown metadata and multiple base candidates remain unmatched. Filenames
// and directory names never establish ownership of a DLC package.
template <typename Package>
int package_parent(const std::vector<Package> &packages, std::size_t child)
{
    const auto &part = packages[child];
    if (!package_addition(part.category) || part.title_id.empty() || part.content_id.size() < 16 ||
        part.content_id.substr(7, 9) != part.title_id)
        return -1;
    int parent = -1;
    for (std::size_t i = 0; i < packages.size(); ++i)
    {
        const auto &base = packages[i];
        if (!package_is_base(base.category) || base.title_id != part.title_id ||
            base.content_id.size() < 16 || base.content_id.substr(7, 9) != base.title_id ||
            base.content_id.substr(0, 7) != part.content_id.substr(0, 7))
            continue;
        if (parent >= 0)
            return -1;
        parent = static_cast<int>(i);
    }
    return parent;
}

enum class PackageInstallMode
{
    selected,
    all_dlc,
    everything
};
struct PackageInstallSelection
{
    std::vector<int> indices;
    std::string error;
};

template <typename Package>
PackageInstallSelection package_install_selection(const std::vector<Package> &packages,
                                                  std::size_t base,
                                                  const std::vector<std::string> &selected,
                                                  PackageInstallMode mode, bool base_installed)
{
    PackageInstallSelection result;
    if (base >= packages.size())
    {
        result.error = "The base package is missing.";
        return result;
    }
    std::vector<int> updates, dlc;
    bool has_update = false;
    for (std::size_t i = 0; i < packages.size(); ++i)
    {
        if (package_parent(packages, i) != static_cast<int>(base))
            continue;
        const auto &part = packages[i];
        const bool picked =
            std::find(selected.begin(), selected.end(), part.entry) != selected.end();
        if (package_dlc(part.category))
        {
            if (picked || mode != PackageInstallMode::selected)
                dlc.push_back(static_cast<int>(i));
        }
        else
        {
            has_update = true;
            if (picked && mode != PackageInstallMode::all_dlc)
                updates.push_back(static_cast<int>(i));
        }
    }
    if (updates.size() > 1)
    {
        result.error = "Choose only one update.";
        return result;
    }
    if (mode == PackageInstallMode::everything && has_update && updates.empty())
    {
        result.error = "Choose one update before Install everything.";
        return result;
    }
    if (mode == PackageInstallMode::everything && !base_installed)
        result.indices.push_back(static_cast<int>(base));
    result.indices.insert(result.indices.end(), updates.begin(), updates.end());
    result.indices.insert(result.indices.end(), dlc.begin(), dlc.end());
    return result;
}
} // namespace hui::concepts
