// SPDX-License-Identifier: GPL-3.0-or-later
// Uses the exact production C query functions, extracted by run_dlc_helper_logic.py.
#include "../app/screens/dlc_status_protocol.h"
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

static int g_watchdog = 1, g_appinst_ready, mock_busy, api_calls, init_result, api_result;
static int mock_value = 4, exports_available = 1, began, ended;
static std::uint64_t auth = 7;
#define INSTALL_AUTHID 0x4801000000000013ull
#define RTLD_LAZY 1
static int getpid()
{
    return 1;
}
static std::uint64_t kernel_get_ucred_authid(int)
{
    return auth;
}
static void kernel_set_ucred_authid(int, std::uint64_t id)
{
    auth = id;
}
static void call_begin()
{
    ++began;
}
static void call_end()
{
    ++ended;
}
static int sceAppInstUtilInitialize()
{
    return init_result;
}
static int fake_status(const char *, int *state)
{
    ++api_calls;
    *state = mock_value;
    return api_result;
}
static void *dlopen(const char *, int)
{
    return reinterpret_cast<void *>(1);
}
static void *dlsym(void *, const char *)
{
    return exports_available ? reinterpret_cast<void *>(fake_status) : nullptr;
}
static int install_active()
{
    return mock_busy;
}
static std::vector<std::string> input, output;
static std::size_t input_at;
static int recv_line(int, char *buffer, std::size_t size)
{
    if (input_at >= input.size() || input[input_at].size() >= size)
        return -1;
    std::memcpy(buffer, input[input_at].c_str(), input[input_at].size() + 1);
    ++input_at;
    return 0;
}
static void send_line(int, const char *format, ...)
{
    char b[256];
    va_list args;
    va_start(args, format);
    std::vsnprintf(b, sizeof b, format, args);
    va_end(args);
    output.emplace_back(b);
}
#include "dlc_helper_implementation.inc"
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
static std::vector<std::string> request(const char *line, std::vector<std::string> lines)
{
    input = std::move(lines);
    output.clear();
    input_at = 0;
    run_dlc_query(0, line);
    return output;
}
int main(int argc, char **)
{
    const std::string cid = "EP0001-PPSA01575_00-AVATAR2VCSTRTR03";
    if (argc > 1)
    {
        exports_available = 0;
        auto result = request("NBQ1\t1", {cid});
        check(result == std::vector<std::string>({"D\t" + cid + "\t-1", "OK"}),
              "missing export remains unknown");
        check(api_calls == 0 && auth == 7 && began == ended, "missing export restores credentials");
    }
    else
    {
        auto result = request("NBQ1\t1", {cid});
        check(result == std::vector<std::string>({"D\t" + cid + "\t1", "OK"}),
              "real query path returns installed");
        check(auth == 7 && began == ended && g_appinst_ready,
              "credentials restored after API call");
        mock_value = 0;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t0", "successful absence is returned");
        api_result = -1;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t-1", "API errors never imply absent");
        api_result = 0;
        mock_value = 2;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t-1", "unexpected system state remains unknown");
        mock_busy = 1;
        const int calls = api_calls;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t-1" && api_calls == calls,
              "mock_busy install is not queried");
        mock_busy = 0;
        g_watchdog = 0;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t-1" && api_calls == calls,
              "no watchdog means no system query");
        g_watchdog = 1;
        g_appinst_ready = 0;
        init_result = -1;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t-1" && api_calls == calls,
              "initialization failure remains unknown");
        check(auth == 7 && began == ended, "credentials restored on failure");
        auth = 0;
        result = request("NBQ1\t1", {cid});
        check(result[0] == "D\t" + cid + "\t-1" && api_calls == calls && auth == 0,
              "failed credential read cannot trigger privileged query");
        auth = 7;
        check(request("NBQ1\t0", {}).front().find("ERR ") == 0, "zero count rejected");
        check(request("NBQ1\t129", {}).front().find("ERR ") == 0, "oversized count rejected");
        check(request("NBQ1\t1junk", {}).front().find("ERR ") == 0, "malformed count rejected");
        check(request("NBQ1\t1", {"../../system_data"}).front().find("ERR ") == 0,
              "unsafe identifier rejected");
        check(request("NBQ1\t2", {cid}).front().find("ERR ") == 0, "truncated request rejected");
    }
    std::cout << checks << " production DLC helper checks passed\n";
}
