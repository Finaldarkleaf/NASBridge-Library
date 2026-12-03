// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/smb_folder_policy.hpp"
#include <cstdlib>
#include <iostream>
using namespace hui::concepts;
static int checks;
static void check(bool ok)
{
    ++checks;
    if (!ok)
        std::exit(1);
}
int main()
{
    check(folder_batch_file(true, 1));
    check(folder_batch_file(true, 16ull << 20));
    check(folder_batch_file(true, 200ull << 30));
    check(folder_batch_file(false, (16ull << 20) - 1));
    check(!folder_batch_file(false, 16ull << 20));
    check(folder_batch_workers(true, 16) == 1);
    check(folder_batch_workers(true, 2) == 1);
    check(folder_batch_workers(false, 16) == 16);
    check(smb_connection_limit("Session setup failed (0xc00000d0)"));
    check(smb_connection_limit("STATUS_TOO_MANY_SESSIONS"));
    check(smb_connection_limit("Error 0xC00000CE"));
    check(!smb_connection_limit("Wrong password"));
    check(folder_retry_wait_ms(true, 1) == 30000);
    check(folder_retry_wait_ms(false, 2) == 4000);
    std::cout << checks << " SMB folder-policy checks passed\n";
}
