/* NASBridge read-only DLC status protocol. SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef NASBRIDGE_DLC_STATUS_PROTOCOL_H
#define NASBRIDGE_DLC_STATUS_PROTOCOL_H
#include <stddef.h>
#include <string.h>
#define NB_DLC_PROTO "NBQ1"
#define NB_DLC_BATCH 128
enum { NB_DLC_UNKNOWN = -1, NB_DLC_MISSING = 0, NB_DLC_INSTALLED = 1 };
static inline int nb_dlc_content_id_valid(const char *cid) {
  size_t i;
  if (!cid || strlen(cid) != 36 || cid[6] != '-' || cid[16] != '_' || cid[19] != '-') return 0;
  if (strncmp(cid + 7, "PPSA", 4) && strncmp(cid + 7, "CUSA", 4)) return 0;
  for (i = 0; i < 36; ++i) {
    const char c = cid[i];
    if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) return 0;
  }
  for (i = 2; i < 6; ++i) if (cid[i] < '0' || cid[i] > '9') return 0;
  for (i = 11; i < 16; ++i) if (cid[i] < '0' || cid[i] > '9') return 0;
  return cid[17] >= '0' && cid[17] <= '9' && cid[18] >= '0' && cid[18] <= '9';
}
static inline int nb_dlc_api_state(int rc, int value) {
  if (rc != 0) return NB_DLC_UNKNOWN;
  /* PS5 completed add-on state is 4; intermediate values are not success. */
  return value == 4 ? NB_DLC_INSTALLED : value == 0 ? NB_DLC_MISSING : NB_DLC_UNKNOWN;
}
#endif
