// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/pkg.hpp"
#include "../app/screens/pkg_type.hpp"
#include <cstdlib>
#include <iostream>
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
void be32(std::string &b, std::size_t at, std::uint32_t v)
{
    for (int i = 0; i < 4; ++i)
        b[at + i] = static_cast<char>(v >> ((3 - i) * 8));
}
std::string package(const std::string &param, std::uint32_t type = 1, std::uint32_t flags = 0,
                    std::uint32_t marker = 0, bool lih = false)
{
    constexpr std::size_t cnt = 0x200;
    std::string b(cnt + 0x200, '\0');
    b.replace(0, 4,
              lih ? "\x7f"
                    "LIH"
                  : "\x7f"
                    "FIH");
    b[(lih ? 0x30 : 0x58) + 1] = 2; // little-endian CNT offset 0x200
    b.replace(cnt, 4,
              "\x7f"
              "CNT");
    be32(b, cnt + 4, type);
    be32(b, cnt + 0x78, flags);
    be32(b, cnt + 0x10, marker ? 2 : 1);
    be32(b, cnt + 0x18, 0x100);
    const std::string id = "EP0001-PPSA01575_00-AVATAR2VCSTRTR03X";
    b.replace(cnt + 0x40, id.size(), id);
    be32(b, cnt + 0x100, 0x2000);
    be32(b, cnt + 0x110, 0x200);
    be32(b, cnt + 0x114, static_cast<std::uint32_t>(param.size()));
    if (marker)
        be32(b, cnt + 0x120, marker);
    return b + param;
}
PkgInfo read(const std::string &b)
{
    PkgReader reader([&](std::uint64_t offset, std::size_t size, std::string *out) {
        if (offset > b.size() || size > b.size() - static_cast<std::size_t>(offset))
            return false;
        *out = b.substr(static_cast<std::size_t>(offset), size);
        return true;
    });
    PkgInfo info;
    std::string why;
    check(reader.open(&info, &why), "synthetic package opens");
    return info;
}
} // namespace
int main()
{
    const std::string dlc =
        R"({"titleId":"PPSA01575","contentVersion":"01.000.000","localizedParameters":{"defaultLanguage":"en-US","en-US":{"titleName":"DLC without category"}}})";
    const auto info = read(package(dlc));
    check(info.category == "ac" && info.kind() == "add-on",
          "CNT type 1 with DLC-style JSON is recognized");
    check(info.title == "DLC without category" && info.title_id == "PPSA01575",
          "real JSON reader retains title and ID");
    check(info.version == "01.000.000", "real JSON reader retains version");
    check(read(package(dlc, 0)).category.empty(), "no type evidence remains unknown");
    check(read(package("", 1)).category.empty(), "missing param cannot establish DLC");
    check(read(package(R"({"applicationDrmType":"standard","applicationCategoryType":0})"))
                  .category == "gd",
          "base fields prevent CNT type 1 being mistaken for DLC");
    check(read(package(R"({"category":"addcont","applicationDrmType":"standard"})")).category ==
              "ac",
          "addcont is DLC");
    check(read(package(R"({"applicationCategoryType":"ac"})")).category == "ac",
          "string application category is supported");
    check(read(package(R"({"category":"gd"})")).category == "ac",
          "DLC-style CNT can override PS5 gd without standard app fields");
    check(read(package(dlc, 1, 0x40000000)).category == "gp", "patch flags take precedence");
    check(read(package(dlc, 0x1e)).category == "gp", "delta CNT type is an update");
    check(read(package(dlc, 0x41000000)).category == "gp", "alternate delta type is an update");
    check(read(package(dlc, 1, 0, 0x1008)).category == "gp", "playgo patch entry is an update");
    check(read(package(dlc, 1, 0, 0x0407)).category == "gp", "target delta entry is an update");
    check(read(package(dlc, 1, 0, 0x0408)).category == "gp", "origin delta entry is an update");
    check(read(package(dlc, 1, 0, 0, true)).category == "gp", "LIH wrapper is an update");
    check(classify_package(false, false, 1, 0, false, false, false, "gd") == "gd",
          "PS4 gd is not DLC");
    check(classify_package(false, false, 1, 0, false, false, false, "") == "",
          "unknown PS4 remains unknown");
    check(classify_package(false, false, 1, 0, false, false, false, "bd") == "gd",
          "PS4 base aliases normalized");
    check(!package_is_base("") && !package_is_base("gp") && !package_is_base("ac"),
          "unknown and additions cannot claim installed base status");
    check(package_is_base("gd"), "recognized bases can match installed titles");
    PkgReader broken([](std::uint64_t, std::size_t, std::string *out) {
        *out = "bad";
        return true;
    });
    PkgInfo invalid;
    std::string why;
    check(!broken.open(&invalid, &why), "truncated package rejected");
    std::cout << checks << " package reader checks passed\n";
}
