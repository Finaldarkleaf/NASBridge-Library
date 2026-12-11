// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/transfer_history.hpp"

#include <iostream>

using namespace hui::concepts;
int main()
{
    int failures = 0;
    const auto check = [&](bool yes, const char *message)
    {
        std::cout << (yes ? "PASS " : "FAIL ") << message << '\n';
        failures += !yes;
    };
    TransferHistory items;
    TransferRecord failure{HistoryOutcome::failed, 1800000000, true, "my/pkg",
                           "A \"quoted\" title \\ source", "/data/homebrew",
                           "smb:nas:445/share", history_reason("Oops\n alice:sekret at smb://alice:sekret@nas/a",
                                                              "alice", "sekret")};
    record_transfer(items, failure);
    record_transfer(items, {HistoryOutcome::copied, 1800000001, false, "B", "Another game",
                            "/data/homebrew", "nas:80/games", ""});
    const auto saved = history_to_text(items);
    const auto loaded = history_from_text(saved);
    check(loaded.size() == 2 && history_to_text(loaded) == saved, "round-trip preserves ordering and quoted titles");
    check(saved.find("alice") == saved.npos && saved.find("sekret") == saved.npos &&
          failure.reason.find('\n') == failure.reason.npos, "credentials and control characters are scrubbed");
    check(failed_transfer(failure), "failed entry can be considered for retry");
    check(!failed_transfer(items.front()), "completed copy cannot be retried");
    check(matches_transfer(failure, "my/pkg", "/data/homebrew", "smb:nas:445/share", true),
          "identity matches the same queued item");
    check(!matches_transfer(failure, "my/pkg", "/data/homebrew", "smb:other:445/share", true),
          "different share does not match");
    check(!matches_transfer(failure, "my/pkg", "/data/homebrew", "smb:nas:445/share", false),
          "download and install are separate items");
    check(history_from_text("wrong version\n" + saved).empty(), "unknown format fails closed");
    check(history_from_text(saved + "99 0 0 \"oops\"\n").size() == 2, "malformed rows do not corrupt valid ones");
    for (int i = 0; i < 50; ++i) record_transfer(items, failure);
    check(items.size() == kHistoryLimit && history_from_text(history_to_text(items)).size() == kHistoryLimit,
          "history has a fixed retention limit");
    check(history_from_text(std::string(kHistoryFileLimit + 1, 'a')).empty(), "oversized history is ignored");
    return failures != 0;
}
