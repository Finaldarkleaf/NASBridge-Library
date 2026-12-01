// NASBridge - live DLC installation status, keyed by full content ID.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "dlc_status_protocol.h"
#if defined(__PROSPERO__)
#include <time.h>
#else
#include <chrono>
#endif
#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace hui::concepts
{
enum class DlcState
{
    unknown = NB_DLC_UNKNOWN,
    missing = NB_DLC_MISSING,
    installed = NB_DLC_INSTALLED
};
inline std::uint64_t dlc_clock_ms()
{
#if defined(__PROSPERO__)
    timespec now{};
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        return 0;
    return static_cast<std::uint64_t>(now.tv_sec) * 1000 +
           static_cast<std::uint64_t>(now.tv_nsec) / 1000000;
#else
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                          std::chrono::steady_clock::now().time_since_epoch())
                                          .count());
#endif
}
inline DlcState parse_dlc_reply(const std::string &cid, const std::string &reply)
{
    if (!nb_dlc_content_id_valid(cid.c_str()))
        return DlcState::unknown;
    const std::string prefix = "D\t" + cid + "\t";
    if (reply == prefix + "1")
        return DlcState::installed;
    if (reply == prefix + "0")
        return DlcState::missing;
    return DlcState::unknown;
}
inline const char *dlc_state_label(DlcState state)
{
    return state == DlcState::installed ? "Installed"
           : state == DlcState::missing ? "Not installed"
                                        : "Unknown";
}
struct DlcStatusSnapshot
{
    std::map<std::string, DlcState> states;
    std::uint64_t checked_at = 0;
    bool checking = false;
    DlcState state(const std::string &cid, std::uint64_t now = dlc_clock_ms()) const
    {
        if (!nb_dlc_content_id_valid(cid.c_str()) || checked_at == 0 || now < checked_at ||
            now - checked_at > 15000)
            return DlcState::unknown;
        const auto found = states.find(cid);
        return found == states.end() ? DlcState::unknown : found->second;
    }
};
struct MissingDlcSelection
{
    std::vector<int> indices;
    int unknown = 0;
    int installed = 0;
};
inline MissingDlcSelection missing_dlc_selection(
    const std::vector<std::pair<int, std::string>> &candidates, const DlcStatusSnapshot &status,
    std::uint64_t now = dlc_clock_ms())
{
    MissingDlcSelection result;
    std::set<std::string> seen;
    for (const auto &item : candidates)
    {
        if (!seen.insert(item.second).second)
            continue;
        const DlcState state = status.state(item.second, now);
        if (state == DlcState::missing)
            result.indices.push_back(item.first);
        else if (state == DlcState::installed)
            ++result.installed;
        else
            ++result.unknown;
    }
    return result;
}
// Worker calls the copy helper's read-only query. No console calls run on the UI thread.
class DlcStatusWatcher
{
  public:
    DlcStatusWatcher();
    ~DlcStatusWatcher();
    DlcStatusWatcher(const DlcStatusWatcher &) = delete;
    DlcStatusWatcher &operator=(const DlcStatusWatcher &) = delete;
    void watch(std::vector<std::string> ids); // empty stops polling and clears results
    void refresh();                           // clears old results immediately
    DlcStatusSnapshot latest() const;
    struct Shared;

  private:
    std::shared_ptr<Shared> shared_;
};
} // namespace hui::concepts
