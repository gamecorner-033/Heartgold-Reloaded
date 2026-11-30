#include <stdint.h>

#define PTR_DWC_MGR           ((uint8_t *volatile *)0x0221A680u)
#define DWC_MGR_OFF_WIFILIST  0x0F10u
#define DWC_MGR_OFF_SAVEDATA  0x0F78u
#define DWC_MGR_OFF_ONLINE    0x1044u

#define WIFILIST_OFF_MYPID    0x001Cu
#define WIFILIST_OFF_FRIENDS  0x0040u
#define WIFILIST_OFF_INFO     0x01C0u

#define WIFILIST_MAX_FRIENDS    32u
#define WIFILIST_INFO_STRIDE    0x38u
#define WIFILIST_INFO_OFF_GROUP 0x00u
#define WIFILIST_INFO_OFF_NAME  0x10u
#define WIFILIST_INFO_OFF_SEX   0x2Eu

typedef struct {
    int32_t profile;
    uint32_t date;
    const char *message;
} GPRecvBuddyMessageArg;

typedef int (*orig_buddy_auth_fn)(void *gp, GPRecvBuddyMessageArg *arg);
typedef int (*send_server_bm_fn)(void *gp, int pid, int type, const char *msg);
typedef uint16_t *(*get_player_status_fn)(void *saveData);

static inline char wfc_hex_digit(uint32_t v) {
    v &= 0xFu;
    return (char)(v < 10u ? ('0' + v) : ('A' + (v - 10u)));
}

static int wfc_parse_hex_nibble(char c) {
    if (c >= '0' && c <= '9') {
        return (int)(c - '0');
    }
    if (c >= 'A' && c <= 'F') {
        return (int)(c - 'A' + 10);
    }
    if (c >= 'a' && c <= 'f') {
        return (int)(c - 'a' + 10);
    }
    return -1;
}

static int wfc_parse_hex16(const char *p) {
    uint32_t val = 0u;
    for (uint32_t i = 0; i < 4u; i++) {
        int nib = wfc_parse_hex_nibble(p[i]);
        if (nib < 0) {
            return -1;
        }
        val = (val << 4) | (uint32_t)nib;
    }
    return (int)val;
}

/**
 * Intercept GPCM buddy messages (`HGRQ` / `HGRF:`) to sync Trainer Names and auto-friend slots live.
 */
int hook_recv_buddy_msg(void *gp, GPRecvBuddyMessageArg *arg) {
    const char *msg;
    if (!arg || !arg->message) {
        return ((orig_buddy_auth_fn)0x021F02DCu)(gp, arg);
    }
    msg = arg->message;

    /* Server requesting exact Gen 4 Trainer Name */
    if (msg[0] == 'H' && msg[1] == 'G' && msg[2] == 'R' && msg[3] == 'Q') {
        uint8_t *dwcMgr = *PTR_DWC_MGR;
        if (dwcMgr) {
            void *saveData = *(void **)(dwcMgr + DWC_MGR_OFF_SAVEDATA);
            if (saveData) {
                uint16_t *pname = ((get_player_status_fn)0x02028E9Du)(saveData);
                if (pname) {
                    char out[40];
                    out[0] = 'H';
                    out[1] = 'G';
                    out[2] = 'R';
                    out[3] = 'N';
                    out[4] = ':';
                    for (uint32_t i = 0; i < 8u; i++) {
                        uint16_t ch = pname[i];
                        uint32_t off = 5u + i * 4u;
                        out[off + 0u] = wfc_hex_digit(ch >> 12);
                        out[off + 1u] = wfc_hex_digit(ch >> 8);
                        out[off + 2u] = wfc_hex_digit(ch >> 4);
                        out[off + 3u] = wfc_hex_digit(ch);
                    }
                    out[37] = '\0';
                    ((send_server_bm_fn)0x02201AE8u)(gp, 0, 1, out);
                }
            }
        }
        return 1;
    }

    /* Server pushing an auto-friend profile + Gen 4 Trainer Name */
    if (msg[0] == 'H' && msg[1] == 'G' && msg[2] == 'R' && msg[3] == 'F' && msg[4] == ':') {
        uint8_t *dwcMgr = *PTR_DWC_MGR;
        uint8_t *wifiList;
        int32_t peer_pid = arg->profile;
        int32_t my_pid;
        uint16_t parsed_name[8];
        int32_t slot = -1;
        int32_t free_slot = -1;

        if (!dwcMgr) {
            return 1;
        }
        wifiList = *(uint8_t **)(dwcMgr + DWC_MGR_OFF_WIFILIST);
        if (!wifiList) {
            return 1;
        }
        my_pid = *(int32_t *)(wifiList + WIFILIST_OFF_MYPID);
        if (peer_pid <= 0 || peer_pid == my_pid) {
            return 1;
        }

        for (uint32_t i = 0; i < 8u; i++) {
            int v = wfc_parse_hex16(msg + 5u + i * 4u);
            if (v < 0) {
                return 1;
            }
            parsed_name[i] = (uint16_t)v;
        }

        for (uint32_t i = 0; i < WIFILIST_MAX_FRIENDS; i++) {
            uint32_t *fd = (uint32_t *)(wifiList + WIFILIST_OFF_FRIENDS + i * 12u);
            uint32_t dtype = (fd[0] >> 11) & 3u;
            if (dtype == 3u && (int32_t)fd[1] == peer_pid) {
                slot = (int32_t)i;
                break;
            }
            if (dtype == 0u && free_slot < 0) {
                free_slot = (int32_t)i;
            }
        }

        {
            uint32_t is_new = 0u;
            if (slot < 0) {
                if (free_slot >= 0) {
                    slot = free_slot;
                } else {
                    for (int32_t i = (int32_t)WIFILIST_MAX_FRIENDS - 1; i >= 0; i--) {
                        if (dwcMgr[DWC_MGR_OFF_ONLINE + (uint32_t)i] == 0u) {
                            slot = i;
                            break;
                        }
                    }
                    if (slot < 0) {
                        return 1;
                    }
                }
                is_new = 1u;
            }

            {
                uint32_t *fd = (uint32_t *)(wifiList + WIFILIST_OFF_FRIENDS + (uint32_t)slot * 12u);
                uint8_t *info = wifiList + WIFILIST_OFF_INFO + (uint32_t)slot * WIFILIST_INFO_STRIDE;
                uint16_t *group_dst = (uint16_t *)(info + WIFILIST_INFO_OFF_GROUP);
                uint16_t *name_dst = (uint16_t *)(info + WIFILIST_INFO_OFF_NAME);

                if (is_new) {
                    fd[0] = 0x00003800u;
                    fd[1] = (uint32_t)peer_pid;
                    fd[2] = 0u;
                    for (uint32_t b = 0; b < WIFILIST_INFO_STRIDE; b++) {
                        info[b] = 0u;
                    }
                    info[WIFILIST_INFO_OFF_SEX] = 2u;
                } else {
                    fd[0] = (fd[0] & ~(7u << 11)) | 0x00003800u;
                }

                /* Always keep groupName cleanly terminated (also heals slots saved before this fix) */
                group_dst[0] = 0xFFFFu;
                group_dst[7] = 0xFFFFu;

                for (uint32_t i = 0; i < 8u; i++) {
                    name_dst[i] = parsed_name[i];
                }
                name_dst[7] = 0xFFFFu;
            }
        }
        return 1;
    }

    return ((orig_buddy_auth_fn)0x021F02DCu)(gp, arg);
}
