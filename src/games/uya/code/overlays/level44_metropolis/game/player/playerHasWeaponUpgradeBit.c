/* shelf-compile-profile: opt_stack */

#include "uya_overlay_types.h"

extern unsigned char g_weaponUpgradeStore[];

int playerHasWeaponUpgradeBit_Metropolis(const unsigned char *p, int weaponId)
{
    union {
        unsigned char b[8];
        unsigned int w[2];
        unsigned short s[4];
    } gathered;
    const unsigned char *field = p + 0x1A41;
    unsigned short result;

    if (*field == 0) {
        result = 0;
    } else {
        unsigned int marker = *field;
        unsigned int col = marker + 1;
        unsigned int row = ((unsigned int)field - marker) & 7;
        int step;
        unsigned char *dst = gathered.b;
        for (step = 0; step < 24; step += 3) {
            *dst++ = g_weaponUpgradeStore[((row + step) & 7) * 209 + col];
        }
        gathered.w[0] ^= (unsigned int)field;
        gathered.w[1] ^= gathered.w[0];
        {
            unsigned int v = gathered.w[1];
            unsigned int hi = v >> 16;
            gathered.w[1] = hi / (((v ^ hi) << 16) + 1);
            result = gathered.s[2];
        }
    }
    return ((int)(short)result >> weaponId) & 1;
}
