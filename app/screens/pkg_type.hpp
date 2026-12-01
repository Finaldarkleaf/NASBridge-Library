// NASBridge - Package metadata classification.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstdint>
#include <string>

namespace hui::concepts
{
inline std::string canonical_package_category(const std::string &category)
{
    if (category.compare(0, 2, "gp") == 0)
        return "gp";
    if (category.compare(0, 2, "ac") == 0 || category.compare(0, 2, "al") == 0 ||
        category == "addcont")
        return "ac";
    if (category == "gd" || category == "bd" || category == "gc" || category == "wt")
        return "gd";
    return "";
}

inline bool package_is_base(const std::string &category)
{
    return category == "gd";
}

// Based on package metadata signals documented by itsPLK/ps5-pkg-manager.
// Unknowns remain unknown: absence of an add-on indicator is not base proof.
inline std::string classify_package(bool ps5, bool lih, std::uint32_t cnt_type, std::uint32_t flags,
                                    bool patch_entries, bool has_param, bool base_metadata,
                                    const std::string &category)
{
    const std::string explicit_type = canonical_package_category(category);
    const bool delta_type = (cnt_type & 0xffu) == 0x1eu || (cnt_type & 0xff000000u) == 0x41000000u;
    if (lih || (flags & 0x40100000u) != 0 || patch_entries || delta_type || explicit_type == "gp")
        return "gp";
    if (explicit_type == "ac")
        return "ac";
    if (!ps5)
        return explicit_type; // PS4 type 1 alone can also be a base.
    if (has_param && (cnt_type & 0xffu) == 1u && !base_metadata &&
        (category.empty() || explicit_type == "gd"))
        return "ac";
    if (explicit_type == "gd")
        return "gd";
    // Recognize a PS5 base only with both a parsed param and standard app fields.
    if (category.empty() && has_param && base_metadata && cnt_type != 0)
        return "gd";
    return "";
}
} // namespace hui::concepts
