/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 D_003B6FE0[];

static inline int readPlayerStateByte(u8 *p) {
    u32 sp[2];
    if (*p == 0) {
        return 0;
    } else {
        u8 k = *p;
        int t1 = k + 1;
        int t0 = ((u32)p - k) & 7;
        u8 *dst = (u8 *)sp;
        int i;
        for (i = 0; i < 40; i += 5) {
            int idx = (t0 + i) & 7;
            *dst++ = D_003B6FE0[t1 + ((idx << 8) - idx)];
        }
        sp[0] ^= (u32)p;
        sp[1] ^= sp[0];
        return sp[1];
    }
}

void playerClearAttachedMobyFlagBit0_Metropolis(u8 *player) {
    u8 *moby = *(u8 **)(player + 0x424);
    int i;
    *(u16 *)(moby + 0x34) &= ~1;
    if ((readPlayerStateByte(player + 0x19E4) ^ 0x90) == 0) {
        *(u32 *)(*(u8 **)(player + 0x424) + 0x98) = 0;
    } else {
        u8 *m = *(u8 **)(player + 0x424);
        *(u32 *)(m + 0x98) = *(u32 *)(*(u8 **)(m + 0x24) + 0x10);
    }

    for (i = 0; i < 6; i++) {
        u8 *slot = player + i * 0x50;
        u8 *m0 = *(u8 **)(slot + 0x450);
        u8 *m1;
        if (m0 != 0) {
            *(u16 *)(m0 + 0x34) &= ~1;
        }
        m1 = *(u8 **)(slot + 0x454);
        if (m1 != 0) {
            *(u16 *)(m1 + 0x34) &= ~1;
        }
    }

    if (*(int *)(player + 0x251C) != 0 && *(int *)(player + 0x478) == 10) {
        u8 *m0 = *(u8 **)(player + 0x450);
        u8 *m1;
        if (m0 != 0) {
            *(u16 *)(m0 + 0x34) |= 1;
        }
        m1 = *(u8 **)(player + 0x454);
        if (m1 != 0) {
            *(u16 *)(m1 + 0x34) |= 1;
        }
    }

    if (*(short *)(player + 0x2480) != 0) {
        u8 *m0 = *(u8 **)(player + 0x540);
        u8 *m1;
        if (m0 != 0) {
            *(u16 *)(m0 + 0x34) |= 0x41;
        }
        m1 = *(u8 **)(player + 0x544);
        if (m1 != 0) {
            *(u16 *)(m1 + 0x34) |= 0x41;
        }
    }

    if ((player[0x1A10] != 0 && *(int *)(player + 0x478) == 10) || player[0x1A0B] != 0) {
        u8 *m0 = *(u8 **)(player + 0x450);
        if (m0 != 0) {
            *(u16 *)(m0 + 0x34) |= 0x41;
        }
    }
}
