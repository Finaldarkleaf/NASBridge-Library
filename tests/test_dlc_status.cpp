// SPDX-License-Identifier: GPL-3.0-or-later
#include "../app/screens/dlc_status.hpp"
#include <cstdlib>
#include <iostream>
using namespace hui::concepts;
namespace
{
int checks = 0;
void check(bool yes, const char *name)
{
    ++checks;
    if (!yes)
    {
        std::cerr << "FAIL: " << name << '\n';
        std::exit(1);
    }
}
} // namespace
int main()
{
    const std::string a = "EP0001-PPSA01575_00-AVATAR2VCSTRTR03";
    const std::string b = "EP0001-PPSA01575_00-AVATAR2VCSTRTR04";
    const std::string c = "EP0001-PPSA01575_00-AVATAR2VCSTRTR05";
    check(nb_dlc_content_id_valid(a.c_str()) != 0, "full PS5 content ID accepted");
    check(nb_dlc_content_id_valid("UP0000-CUSA01234_00-0000000000000000") != 0,
          "full PS4 content ID accepted");
    check(!nb_dlc_content_id_valid("PPSA01575"), "title ID alone is not a DLC identity");
    check(!nb_dlc_content_id_valid((a + "\n").c_str()), "newline injection rejected");
    check(!nb_dlc_content_id_valid("../../system_data"), "path input rejected");
    check(!nb_dlc_content_id_valid("EP0001-PPSAX1575_00-AVATAR2VCSTRTR03"),
          "invalid title number rejected");
    check(nb_dlc_api_state(0, 4) == NB_DLC_INSTALLED, "successful installed response");
    check(nb_dlc_api_state(0, 0) == NB_DLC_MISSING, "successful absent response");
    check(nb_dlc_api_state(-1, 0) == NB_DLC_UNKNOWN, "API failure is not absent");
    check(nb_dlc_api_state(0, 1) == NB_DLC_UNKNOWN, "intermediate state 1 is not installed");
    check(nb_dlc_api_state(0, 3) == NB_DLC_UNKNOWN, "intermediate state 3 is not installed");
    check(nb_dlc_api_state(0, 2) == NB_DLC_UNKNOWN, "unrecognized state is not absent");
    check(nb_dlc_api_state(0, -1) == NB_DLC_UNKNOWN, "negative state unknown");
    check(parse_dlc_reply(a, "D\t" + a + "\t1") == DlcState::installed, "installed wire response");
    check(parse_dlc_reply(a, "D\t" + a + "\t0") == DlcState::missing, "missing wire response");
    check(parse_dlc_reply(a, "D\t" + a + "\t-1") == DlcState::unknown, "unknown wire response");
    check(parse_dlc_reply(a, "D\t" + b + "\t0") == DlcState::unknown,
          "different DLC cannot supply status");
    check(parse_dlc_reply(a, "D\t" + a + "\t0junk") == DlcState::unknown,
          "malformed response rejected");
    check(parse_dlc_reply(a, "ERR request old helper") == DlcState::unknown,
          "old helper error is unknown");
    DlcStatusSnapshot status;
    status.checked_at = 1000;
    status.states[a] = DlcState::installed;
    status.states[b] = DlcState::missing;
    status.states[c] = DlcState::unknown;
    check(status.state(a, 2000) == DlcState::installed, "fresh installed evidence retained");
    check(status.state(b, 2000) == DlcState::missing, "fresh absent evidence retained");
    check(status.state(a, 17000) == DlcState::unknown, "stale installed evidence expires");
    check(status.state(b, 17000) == DlcState::unknown, "stale absent evidence expires");
    check(status.state(a, 999) == DlcState::unknown, "clock rollback cannot imply installed");
    check(status.state("bad", 2000) == DlcState::unknown, "invalid identity unknown");
    auto choice = missing_dlc_selection({{1, a}, {2, b}, {3, c}, {4, b}}, status, 2000);
    check(choice.indices == std::vector<int>({2}),
          "only confirmed missing selected and duplicate IDs skipped");
    check(choice.installed == 1 && choice.unknown == 1, "installed and unknown counts retained");
    choice = missing_dlc_selection({{1, a}, {2, b}}, status, 17000);
    check(choice.indices.empty() && choice.unknown == 2, "stale results cannot queue installs");
    choice = missing_dlc_selection({{1, a}, {2, b}}, DlcStatusSnapshot{}, 2000);
    check(choice.indices.empty() && choice.unknown == 2,
          "failed or pending query cannot queue installs");
    std::cout << checks << " DLC status checks passed\n";
}
