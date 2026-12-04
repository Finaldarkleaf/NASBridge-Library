// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/dlc_status.hpp"
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <thread>
using namespace hui::concepts;
static std::atomic<bool> block_query{false}, entered{false};
static std::atomic<int> calls{0};
namespace hui::concepts
{
std::map<std::string, DlcState> query_dlc_with_helper(const std::vector<std::string> &ids,
                                                      const std::function<bool()> &stopping)
{
    ++calls;
    entered.store(true);
    while (block_query.load() && !stopping())
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    std::map<std::string, DlcState> result;
    for (const auto &id : ids)
        result[id] = DlcState::missing;
    return result;
}
} // namespace hui::concepts
static int checks;
static void check(bool ok, const char *name)
{
    ++checks;
    if (!ok)
    {
        std::cerr << "FAIL: " << name << '\n';
        std::exit(1);
    }
}
template <typename Predicate> bool wait_until(Predicate ready)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!ready() && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    return ready();
}
int main()
{
    const std::string a = "EP0001-PPSA01575_00-AVATAR2VCSTRTR03";
    const std::string b = "EP0001-PPSA01575_00-AVATAR2VCSTRTR04";
    DlcStatusWatcher watcher;
    watcher.watch({a});
    check(wait_until([&] { return watcher.latest().state(a) == DlcState::missing; }),
          "worker returns status asynchronously");
    block_query.store(true);
    entered.store(false);
    watcher.refresh();
    check(watcher.latest().checking, "refresh immediately exposes Checking state");
    check(watcher.latest().state(a) == DlcState::unknown,
          "refresh invalidates prior result immediately");
    check(wait_until([&] { return entered.load(); }), "refresh launches a new query");
    watcher.watch({b});
    block_query.store(false);
    check(wait_until([&] { return watcher.latest().state(b) == DlcState::missing; }),
          "new game gets its own results");
    check(watcher.latest().states.count(a) == 0,
          "cancelled old query cannot repopulate previous game");
    watcher.watch({});
    check(watcher.latest().states.empty() && watcher.latest().checked_at == 0,
          "closing menu clears results");
    const int before = calls.load();
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    check(calls.load() == before, "closed menu does not poll console");
    std::cout << checks << " DLC watcher checks passed\n";
}
