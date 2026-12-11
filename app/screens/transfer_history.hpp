// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <algorithm>
#include <charconv>
#include <cstdint>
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
    const auto ascii_alnum = [](char c)
    {
        return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    };
    const auto ascii_space = [](char c)
    {
        return c == ' ' || (c >= '\t' && c <= '\r');
    };
    for (std::size_t pos = 0; (pos = reason.find("://", pos)) != std::string::npos;)
    {
        auto begin = pos;
        while (begin > 0 && ascii_alnum(reason[begin - 1])) --begin;
        auto end = pos + 3;
        while (end < reason.size() && !ascii_space(reason[end])) ++end;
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

namespace history_codec
{
inline constexpr std::string_view header = "NASBRIDGE-HISTORY-1\n";

inline void append_number(std::string &out, std::int64_t number)
{
    // A signed decimal int64 needs at most 20 characters.
    char buf[24];
    auto result = std::to_chars(buf, buf + sizeof(buf), number);
    out.append(buf, result.ptr);
    out.push_back(' ');
}

inline void append_quoted(std::string &out, std::string_view value)
{
    out.push_back('"');
    for (char c : value)
    {
        if (c == '"' || c == '\\') out.push_back('\\');
        out.push_back(c);
    }
    out.push_back('"');
    out.push_back(' ');
}

inline void skip_space(std::string_view &row)
{
    while (!row.empty() && row.front() == ' ') row.remove_prefix(1);
}

inline bool take_number(std::string_view &row, std::int64_t &value)
{
    skip_space(row);
    if (row.empty()) return false;
    const auto end = row.data() + row.size();
    const auto parsed = std::from_chars(row.data(), end, value);
    if (parsed.ec != std::errc() || parsed.ptr == end || *parsed.ptr != ' ') return false;
    row.remove_prefix(static_cast<std::size_t>(parsed.ptr - row.data()));
    return true;
}

inline bool take_quoted(std::string_view &row, std::string &value)
{
    skip_space(row);
    if (row.empty() || row.front() != '"') return false;
    row.remove_prefix(1);
    value.clear();
    while (!row.empty())
    {
        char c = row.front();
        row.remove_prefix(1);
        if (c == '"') return row.empty() || row.front() == ' ';
        if (c == '\\')
        {
            if (row.empty()) return false;
            c = row.front();
            row.remove_prefix(1);
            if (c != '"' && c != '\\') return false;
        }
        value.push_back(c);
    }
    return false;
}
} // namespace history_codec

// Keep the version-1 format, but avoid iostream and locale: the PS5 SDK
// does not provide the wide-character locale symbols they pull in.
inline std::string history_to_text(const TransferHistory &items)
{
    using namespace history_codec;
    std::string out(header);
    for (std::size_t i = 0; i < std::min(items.size(), kHistoryLimit); ++i)
    {
        const auto &r = items[i];
        if (r.entry.find_first_of("\r\n") != std::string::npos ||
            r.title.find_first_of("\r\n") != std::string::npos ||
            r.destination.find_first_of("\r\n") != std::string::npos ||
            r.nas.find_first_of("\r\n") != std::string::npos ||
            r.reason.find_first_of("\r\n") != std::string::npos) continue;
        append_number(out, static_cast<int>(r.outcome));
        append_number(out, r.when);
        append_number(out, r.install);
        append_quoted(out, r.entry);
        append_quoted(out, r.title);
        append_quoted(out, r.destination);
        append_quoted(out, r.nas);
        append_quoted(out, r.reason);
        out.back() = '\n';
        if (out.size() > kHistoryFileLimit) return {};
    }
    return out;
}

inline TransferHistory history_from_text(const std::string &text)
{
    using namespace history_codec;
    TransferHistory items;
    std::string_view rest(text);
    if (rest.size() > kHistoryFileLimit || rest.substr(0, header.size()) != header) return items;
    rest.remove_prefix(header.size());
    while (!rest.empty() && items.size() < kHistoryLimit)
    {
        const auto newline = rest.find('\n');
        auto row = rest.substr(0, newline);
        rest.remove_prefix(newline == rest.npos ? rest.size() : newline + 1);
        TransferRecord r;
        std::int64_t outcome = 0, install = 0;
        if (!take_number(row, outcome) || !take_number(row, r.when) || !take_number(row, install) ||
            outcome < 0 || outcome > 3 || install < 0 || install > 1 || r.when < 0 ||
            !take_quoted(row, r.entry) || !take_quoted(row, r.title) ||
            !take_quoted(row, r.destination) || !take_quoted(row, r.nas) ||
            !take_quoted(row, r.reason) || r.entry.empty()) continue;
        skip_space(row);
        if (!row.empty()) continue;
        r.outcome = static_cast<HistoryOutcome>(outcome);
        r.install = install != 0;
        items.push_back(std::move(r));
    }
    return items;
}
} // namespace hui::concepts
