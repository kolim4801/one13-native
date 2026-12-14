/* INI keys for player-specific controller settings, using the existing SDL GUID as the fallback. */
#ifndef JA2N_PAD_PROFILE_H
#define JA2N_PAD_PROFILE_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum { JA2N_PAD_GUID_LENGTH = 32, JA2N_PAD_PROFILE_KEY_SIZE = 36, JA2N_PAD_PLAYER_LIMIT = 6 };

static inline bool ja2n_pad_profile_key(char out[JA2N_PAD_PROFILE_KEY_SIZE], const char *guid, int player)
{
    if (!guid || strlen(guid) != JA2N_PAD_GUID_LENGTH || player < 0 || player > JA2N_PAD_PLAYER_LIMIT)
        return false;
    if (strspn(guid, "0123456789abcdefABCDEF") != JA2N_PAD_GUID_LENGTH)
        return false;

    if (player == 0)
        memcpy(out, guid, JA2N_PAD_GUID_LENGTH + 1);
    else
        snprintf(out, JA2N_PAD_PROFILE_KEY_SIZE, "p%d:%s", player, guid);
    return true;
}

#endif
