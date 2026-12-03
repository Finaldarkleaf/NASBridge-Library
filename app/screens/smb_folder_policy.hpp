// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cctype>
#include <cstdint>
#include <string>
namespace hui::concepts
{
inline bool folder_batch_file(bool smb, std::uint64_t size)
{
    return smb || size < 16ull * 1024ull * 1024ull;
}
inline int folder_batch_workers(bool smb, int requested)
{
    return smb ? 1 : requested;
}
inline bool smb_connection_limit(const std::string &why)
{
    std::string low = why;
    for (char &c : low)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return low.find("0xc00000d0") != std::string::npos ||
           low.find("0xc00000ce") != std::string::npos ||
           low.find("status_request_not_accepted") != std::string::npos ||
           low.find("status_too_many_sessions") != std::string::npos;
}
inline int folder_retry_wait_ms(bool capacity, int failures)
{
    return capacity ? 30000 : failures * 2000;
}
} // namespace hui::concepts
