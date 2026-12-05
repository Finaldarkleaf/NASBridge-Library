// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "package_catalog.hpp"
namespace hui::concepts {
// Compare digit runs numerically without integer conversion or overflow.
inline bool package_title_less(const std::string &a, const std::string &b) {
    std::size_t i=0, j=0;
    while (i<a.size() && j<b.size()) {
        const unsigned char ac=static_cast<unsigned char>(a[i]), bc=static_cast<unsigned char>(b[j]);
        if (std::isdigit(ac) && std::isdigit(bc)) {
            std::size_t ae=i, be=j;
            while(ae<a.size() && std::isdigit(static_cast<unsigned char>(a[ae]))) ++ae;
            while(be<b.size() && std::isdigit(static_cast<unsigned char>(b[be]))) ++be;
            std::size_t az=i, bz=j;
            while(az<ae && a[az]=='0') ++az;
            while(bz<be && b[bz]=='0') ++bz;
            if(ae-az != be-bz) return ae-az < be-bz;
            const int cmp=a.compare(az,ae-az,b,bz,be-bz);
            if(cmp!=0) return cmp<0;
            i=ae; j=be;
        } else {
            const int al=std::tolower(ac), bl=std::tolower(bc);
            if(al!=bl) return al<bl;
            ++i; ++j;
        }
    }
    if(i!=a.size() || j!=b.size()) return i==a.size();
    return a<b; // deterministic ordering for case/leading-zero ties
}
// Metadata-equivalent copies, not a byte-for-byte integrity assertion.
template <typename Package> bool package_same_copy(const Package &a, const Package &b) {
    return package_addition(a.category) && a.category == b.category &&
        a.content_id.size() == 36 && a.content_id == b.content_id &&
        !a.title_id.empty() && a.title_id == b.title_id &&
        !a.version.empty() && a.version == b.version && a.size_known && b.size_known &&
        a.size > 0 && a.size == b.size;
}
template <typename Package>
std::vector<int> package_unique_indices(const std::vector<Package> &packages,
                                        const std::vector<int> &indices) {
    std::vector<int> result;
    for (int index : indices) {
        bool duplicate = false;
        for (int prior : result)
            if (package_same_copy(packages[static_cast<std::size_t>(index)],
                                  packages[static_cast<std::size_t>(prior)])) { duplicate = true; break; }
        if (!duplicate) result.push_back(index);
    }
    return result;
}
inline std::string package_menu_title(std::string title, const std::string &base) {
    for (const std::string &suffix : {std::string(" (add-on)"), std::string(" (update)")})
        if (title.size() > suffix.size() && title.compare(title.size()-suffix.size(), suffix.size(), suffix)==0)
            title.resize(title.size()-suffix.size());
    if (!base.empty() && title.size() > base.size() && title.compare(0,base.size(),base)==0) {
        const std::string rest=title.substr(base.size());
        for (const std::string &separator : {std::string(" - "), std::string(" – "), std::string(" — "), std::string(": ")})
            if (rest.size()>separator.size() && rest.compare(0,separator.size(),separator)==0)
                return rest.substr(separator.size());
    }
    return title;
}
} // namespace hui::concepts
