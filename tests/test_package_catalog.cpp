// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/package_catalog.hpp"
#include "../app/screens/package_menu.hpp"
#include <cstdlib>
#include <iostream>
#include <map>
using namespace hui::concepts;
namespace
{
int checks = 0;
void check(bool value, const char *name)
{
    ++checks;
    if (!value)
    {
        std::cerr << "FAIL: " << name << '\n';
        std::exit(1);
    }
}
struct Package
{
    std::string entry, category, title_id, content_id, version;
    std::uint64_t size = 0;
    bool size_known = false;
};
struct Entry
{
    std::string name;
    bool folder = false;
};
} // namespace
int main()
{
    const Package base{"Avatar/Base.pkg", "gd", "PPSA01234", "EP0000-PPSA01234_00-BASE000000000000",
                       "01.000.000"};
    std::vector<Package> p{
        base,
        {"Avatar/DLC/One/DLC.pkg", "ac", base.title_id, "EP0000-PPSA01234_00-DLC1000000000000",
         "01.000.000"},
        {"Avatar/Update.pkg", "gp", base.title_id, base.content_id, "01.010.000"},
        {"Avatar/DLC/Two/DLC.pkg", "al", base.title_id, "EP0000-PPSA01234_00-DLC2000000000000",
         "01.000.000"},
        {"Avatar/OldUpdate.pkg", "gp", base.title_id, base.content_id, "01.009.000"}};
    check(package_parent(p, 1) == 0 && package_parent(p, 2) == 0 && package_parent(p, 3) == 0,
          "updates and both DLC types belong to their base");
    check(package_parent(p, 0) == -1, "base remains a library tile");
    auto variants = p;
    variants[1].content_id = "UP0000-PPSA01234_00-DLC1000000000000";
    check(package_parent(variants, 1) == -1, "another region is unmatched");
    variants = p;
    variants[1].content_id = "EP0000-PPSA99999_00-DLC1000000000000";
    check(package_parent(variants, 1) == -1, "contradictory title metadata is unmatched");
    variants = p;
    variants[1].title_id.clear();
    check(package_parent(variants, 1) == -1, "missing title metadata is unmatched");
    variants = p;
    variants[1].category.clear();
    check(package_parent(variants, 1) == -1, "filename cannot supply a missing category");
    variants = p;
    variants.push_back(base);
    check(package_parent(variants, 1) == -1, "ambiguous multiple bases are unmatched");
    variants = p;
    variants.erase(variants.begin());
    check(package_parent(variants, 0) == -1, "orphan DLC stays available separately");
    check(package_version_less("01.009.000", "01.010.000"), "numeric version order");
    check(!package_version_less("01.010.000", "01.009.000"), "numeric version reverse order");
    check(!package_version_less("01.000", "1.0.0"), "equivalent numeric versions");
    check(package_version_less("", "1.0"), "unknown version sorts below a known version");
    auto selected = package_install_selection(p, 0, {p[1].entry, p[2].entry},
                                              PackageInstallMode::selected, false);
    check(selected.error.empty() && selected.indices == std::vector<int>({2, 1}),
          "selected update before selected DLC");
    auto dlc = package_install_selection(p, 0, {p[2].entry}, PackageInstallMode::all_dlc, false);
    check(dlc.error.empty() && dlc.indices == std::vector<int>({1, 3}),
          "all DLC excludes base and updates");
    auto all = package_install_selection(p, 0, {p[2].entry}, PackageInstallMode::everything, false);
    check(all.error.empty() && all.indices == std::vector<int>({0, 2, 1, 3}),
          "everything orders base update DLC");
    all = package_install_selection(p, 0, {p[2].entry}, PackageInstallMode::everything, true);
    check(all.indices == std::vector<int>({2, 1, 3}), "installed base is skipped");
    all = package_install_selection(p, 0, {}, PackageInstallMode::everything, false);
    check(!all.error.empty() && all.indices.empty(),
          "everything requires an update choice when updates exist");
    all = package_install_selection(p, 0, {p[2].entry, p[4].entry}, PackageInstallMode::selected,
                                    false);
    check(!all.error.empty() && all.indices.empty(), "two updates cannot be selected");
    selected =
        package_install_selection(p, 0, {"other-game.pkg"}, PackageInstallMode::selected, false);
    check(selected.indices.empty(), "unrelated selected paths cannot enter a game's batch");
    check(package_queue_name(p[1].entry) != package_queue_name(p[3].entry),
          "identical DLC basenames have separate queue identities");
    check(package_queue_name(p[1].entry) == package_queue_name(p[1].entry),
          "queue identity is stable");
    check(package_path("Game.PKG") && !package_path("Game.pkg.zip"),
          "case-insensitive PKG suffix only");

    std::map<std::string, std::vector<Entry>> folders{
        {"PS5", {{"Games", true}}},
        {"PS5/Games", {{"Avatar", true}}},
        {"PS5/Games/Avatar", {{"Base.pkg"}, {"Update.PKG"}, {"DLC", true}, {"sce_sys", true}}},
        {"PS5/Games/Avatar/DLC", {{"One.pkg"}, {"Two.pkg"}, {".hidden.pkg"}}}};
    auto list = [&](const std::string &path, std::vector<Entry> *inside) {
        auto it = folders.find(path);
        if (it == folders.end())
            return false;
        *inside = it->second;
        return true;
    };
    auto progress = [](int, int, const std::string &) {};
    auto scan = discover_packages(
        std::vector<Entry>{{"PS5", true}, {"Root.pkg"}}, list, [] { return false; }, progress);
    check(!scan.incomplete && !scan.cancelled && scan.files.size() == 5,
          "all nested packages plus root package discovered");
    check(scan.files.back().path == "PS5/Games/Avatar/DLC/Two.pkg",
          "nested paths retained as identities");
    scan = discover_packages(
        std::vector<Entry>{{"PS5", true}}, list, [] { return false; }, progress, 2);
    check(scan.incomplete, "depth limit is reported");
    scan = discover_packages(
        std::vector<Entry>{{"PS5", true}}, list, [] { return false; }, progress, 12, 2);
    check(scan.incomplete, "folder limit is reported");
    scan = discover_packages(
        std::vector<Entry>{{"Missing", true}}, list, [] { return false; }, progress);
    check(scan.incomplete, "listing failure is reported");
    scan =
        discover_packages(std::vector<Entry>{{"PS5", true}}, list, [] { return true; }, progress);
    check(scan.cancelled && scan.files.empty(), "cancellation stops discovery");
    auto copy = p[1]; copy.size = 100; copy.size_known = true;
    auto other = copy; other.entry = "Other/DLC.pkg";
    check(package_same_copy(copy, other), "equivalent metadata at different paths groups copies");
    other.version = "02.000.000";
    check(!package_same_copy(copy, other), "different versions stay separate");
    other = copy; other.size++;
    check(!package_same_copy(copy, other), "different sizes stay separate");
    other = copy; other.size_known = false;
    check(!package_same_copy(copy, other), "unknown sizes never group");
    other = copy; other.content_id.clear();
    check(!package_same_copy(copy, other), "missing content IDs never group");
    other = copy; other.category = "gp";
    check(!package_same_copy(copy, other), "updates and DLC never merge");
    other = copy; other.title_id = "PPSA99999";
    check(!package_same_copy(copy, other), "conflicting title IDs never merge");
    other = copy; other.version.clear();
    check(!package_same_copy(copy, other), "unknown versions never merge");
    check(package_menu_title("Avatar - Expansion (add-on)", "Avatar") == "Expansion", "strip repeated game prefix and type suffix");
    check(package_menu_title("Avatar: Expansion", "Avatar") == "Expansion", "strip colon prefix");
    check(package_menu_title("Avatarland", "Avatar") == "Avatarland", "partial name is not stripped");
    check(package_menu_title("Avatar", "Avatar") == "Avatar", "base-only title stays readable");
    check(package_menu_title("Unrelated Pack (add-on)", "Avatar") == "Unrelated Pack", "keep unrelated title");
    auto batch = p;
    for (auto &part : batch) { part.size = 100; part.size_known = true; }
    batch.push_back(batch[1]); batch.back().entry = "Duplicate/DLC.pkg";
    batch.push_back(batch[2]); batch.back().entry = "Duplicate/Update.pkg";
    auto batch_all = package_install_selection(batch, 0, {batch[2].entry}, PackageInstallMode::everything, false);
    check(package_unique_indices(batch, batch_all.indices).size() == 4, "everything queues base, one update and two unique DLC");
    auto dlcs = package_install_selection(batch, 0, {}, PackageInstallMode::all_dlc, true);
    check(package_unique_indices(batch, dlcs.indices).size() == 2, "all DLC queues each metadata-equivalent add-on once");
    check(package_unique_indices(batch, {2,6}).size() == 1, "duplicate update copies collapse in queue selection");
    check(package_unique_indices(batch, {2,4}).size() == 2, "different update versions remain available");
    batch[5].size_known = false;
    check(package_unique_indices(batch, {1,5}).size() == 2, "unknown-sized copy stays independent in batches");
    check(package_title_less("DLC 2", "DLC 10"), "natural sorting puts 2 before 10");
    check(!package_title_less("DLC 10", "DLC 2"), "natural sorting is asymmetric");
    check(package_title_less("Pack 2 Part 3", "Pack 2 Part 12"), "multiple number runs sort naturally");
    check(package_title_less("DLC 99999999999999999999", "DLC 100000000000000000000"), "large numbers never overflow");
    check(!package_title_less("DLC 1", "DLC 1"), "equal titles are not less");
    std::vector<std::string> titles={"DLC 10","DLC 2","DLC 1","DLC 11","DLC 3"};
    std::sort(titles.begin(), titles.end(), package_title_less);
    check(titles==std::vector<std::string>({"DLC 1","DLC 2","DLC 3","DLC 10","DLC 11"}), "complete natural order");
    std::vector<std::string> ties={"dlc 1","DLC 01","DLC 1","DLC 001","DLC 0","DLC 00","DLC"};
    for(const auto &a:ties) for(const auto &b:ties) for(const auto &c:ties)
        check(!(package_title_less(a,b) && package_title_less(b,c)) || package_title_less(a,c), "case and zero ties remain transitive");
    std::cout << checks << " package catalogue checks passed\n";
}
