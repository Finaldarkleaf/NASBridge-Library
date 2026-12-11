// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace hui::concepts
{
enum class HistoryOutcome { copied, handed_off, failed, blocked };

struct TransferRecord
{
    HistoryOutcome outcome = HistoryOutcome::copied;
    std::int64_t when = 0; // UTC, seconds since the epoch
    bool install = false;
    std::string entry, title, destination, nas, reason;
};

inline constexpr std::size_t kHistoryLimit = 30;
inline constexpr std::size_t kHistoryFileLimit = 512 * 1024;
using TransferHistory = std::vector<TransferRecord>; // newest first

inline std::string history_reason(std::string reason, const std::string &user,
                                  const std::string &secret)
{
    // Network errors can contain credentials or URLs. Don't persist either.
    for (std::size_t pos = 0; (pos = reason.find("://", pos)) != std::string::npos;)
    {
        auto begin = pos;
        while (begin > 0 && std::isalnum(static_cast<unsigned char>(reason[begin - 1]))) --begin;
        auto end = pos + 3;
        while (end < reason.size() && !std::isspace(static_cast<unsigned char>(reason[end]))) ++end;
        reason.replace(begin, end - begin, "[URL]");
        pos = begin + 5;
    }
    for (const auto *value : {&secret, &user})
        if (!value->empty())
            for (std::size_t pos = 0; (pos = reason.find(*value, pos)) != std::string::npos;)
            {
                reason.replace(pos, value->size(), "[hidden]");
                pos += 8;
            }
    for (char &c : reason)
        if (static_cast<unsigned char>(c) < 32 || c == 127) c = ' ';
    if (reason.size() > 384)
    {
        std::size_t end = 381;
        while ((static_cast<unsigned char>(reason[end]) & 0xc0) == 0x80) --end;
        reason.resize(end);
        reason += "...";
    }
    return reason;
}

inline bool matches_transfer(const TransferRecord &r, std::string_view entry,
                             std::string_view destination, std::string_view nas, bool install)
{
    return r.entry == entry && r.destination == destination && r.nas == nas && r.install == install;
}

inline bool failed_transfer(const TransferRecord &r)
{
    return r.outcome == HistoryOutcome::failed || r.outcome == HistoryOutcome::blocked;
}

inline void record_transfer(TransferHistory &items, TransferRecord item)
{
    items.insert(items.begin(), std::move(item));
    if (items.size() > kHistoryLimit) items.resize(kHistoryLimit);
}

// The first line versions the format. Quoting preserves spaces and backslashes
// in titles and paths. Unusual multiline records are not persisted.
inline std::string history_to_text(const TransferHistory &items)
{
    std::ostringstream out;
    out << "NASBRIDGE-HISTORY-1\n";
    for (std::size_t i = 0; i < std::min(items.size(), kHistoryLimit); ++i)
    {
        const auto &r = items[i];
        if (r.entry.find_first_of("\r\n") != std::string::npos ||
            r.title.find_first_of("\r\n") != std::string::npos ||
            r.destination.find_first_of("\r\n") != std::string::npos ||
            r.nas.find_first_of("\r\n") != std::string::npos ||
            r.reason.find_first_of("\r\n") != std::string::npos) continue;
        out << static_cast<int>(r.outcome) << ' ' << r.when << ' ' << r.install << ' '
            << std::quoted(r.entry) << ' ' << std::quoted(r.title) << ' '
            << std::quoted(r.destination) << ' ' << std::quoted(r.nas) << ' '
            << std::quoted(r.reason) << '\n';
    }
    auto text = out.str();
    return text.size() <= kHistoryFileLimit ? text : std::string();
}

inline TransferHistory history_from_text(const std::string &text)
{
    TransferHistory items;
    if (text.size() > kHistoryFileLimit) return items;
    std::istringstream in(text);
    std::string line;
    if (!std::getline(in, line) || line != "NASBRIDGE-HISTORY-1") return items;
    while (items.size() < kHistoryLimit && std::getline(in, line))
    {
        std::istringstream row(line);
        TransferRecord r;
        int outcome = 0, install = 0;
        if (!(row >> outcome >> r.when >> install >> std::quoted(r.entry) >>
              std::quoted(r.title) >> std::quoted(r.destination) >> std::quoted(r.nas) >>
              std::quoted(r.reason))) continue;
        row >> std::ws;
        if (!row.eof() || outcome < 0 || outcome > 3 || install < 0 || install > 1 ||
            r.entry.empty() || r.when < 0) continue;
        r.outcome = static_cast<HistoryOutcome>(outcome);
        r.install = install != 0;
        items.push_back(std::move(r));
    }
    return items;
}
} // namespace hui::concepts
