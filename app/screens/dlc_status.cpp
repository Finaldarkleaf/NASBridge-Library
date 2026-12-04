// SPDX-License-Identifier: GPL-3.0-or-later
#include "concepts/dlc_status.hpp"
#include "concepts/copy_helper.hpp"
#include <algorithm>
#include <atomic>
#include <mutex>
#include <pthread.h>
#include <time.h>

namespace hui::concepts
{
struct DlcStatusWatcher::Shared
{
    std::mutex lock;
    std::atomic<bool> stop{false};
    std::vector<std::string> ids;
    std::uint64_t generation = 0;
    DlcStatusSnapshot latest;
};
namespace
{
void *watch_dlc(void *argument)
{
    auto shared = *static_cast<std::shared_ptr<DlcStatusWatcher::Shared> *>(argument);
    delete static_cast<std::shared_ptr<DlcStatusWatcher::Shared> *>(argument);
    std::uint64_t seen = 0, next = 0;
    while (!shared->stop.load())
    {
        std::vector<std::string> ids;
        std::uint64_t generation;
        {
            std::lock_guard<std::mutex> hold(shared->lock);
            generation = shared->generation;
            if (!shared->ids.empty() && (generation != seen || dlc_clock_ms() >= next))
            {
                ids = shared->ids;
                shared->latest.checking = true;
            }
        }
        if (!ids.empty())
        {
            const auto cancelled = [&]() {
                if (shared->stop.load())
                    return true;
                std::lock_guard<std::mutex> hold(shared->lock);
                return generation != shared->generation;
            };
            const std::uint64_t started = dlc_clock_ms();
            const auto states = query_dlc_with_helper(ids, cancelled);
            const std::uint64_t now = dlc_clock_ms();
            std::lock_guard<std::mutex> hold(shared->lock);
            if (generation == shared->generation && !shared->stop.load())
            {
                shared->latest.states = states;
                shared->latest.checked_at = started;
                shared->latest.checking = false;
            }
            seen = generation;
            next = now + 5000;
        }
        timespec step{0, 100000000};
        nanosleep(&step, nullptr);
    }
    return nullptr;
}
} // namespace
DlcStatusWatcher::DlcStatusWatcher() : shared_(std::make_shared<Shared>())
{
    auto *argument = new std::shared_ptr<Shared>(shared_);
    pthread_attr_t attributes;
    pthread_attr_init(&attributes);
    pthread_attr_setstacksize(&attributes, 256 * 1024);
    pthread_t thread{};
    if (pthread_create(&thread, &attributes, watch_dlc, argument) == 0)
        pthread_detach(thread);
    else
        delete argument; // all results remain Unknown
    pthread_attr_destroy(&attributes);
}
DlcStatusWatcher::~DlcStatusWatcher()
{
    shared_->stop.store(true);
}
void DlcStatusWatcher::watch(std::vector<std::string> ids)
{
    ids.erase(
        std::remove_if(ids.begin(), ids.end(),
                       [](const std::string &id) { return !nb_dlc_content_id_valid(id.c_str()); }),
        ids.end());
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    std::lock_guard<std::mutex> hold(shared_->lock);
    shared_->ids = std::move(ids);
    ++shared_->generation;
    shared_->latest = {};
    shared_->latest.checking = !shared_->ids.empty();
}
void DlcStatusWatcher::refresh()
{
    std::lock_guard<std::mutex> hold(shared_->lock);
    ++shared_->generation;
    shared_->latest = {};
    shared_->latest.checking = !shared_->ids.empty();
}
DlcStatusSnapshot DlcStatusWatcher::latest() const
{
    std::lock_guard<std::mutex> hold(shared_->lock);
    return shared_->latest;
}
} // namespace hui::concepts
