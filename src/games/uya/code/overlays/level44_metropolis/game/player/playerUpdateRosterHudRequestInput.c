/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int active;
    u8 pad4[24];
} TimedSlot;

extern u8 D_003B6FE0[];
extern TimedSlot D_003A18A0[];

void vaFastDecTimeShort_Metropolis(short *);
int padGetPressedMask_Metropolis(void *);
int padGetReleasedMask_Metropolis(void *);
void uiMarkPlayerRosterSlotDirty_Metropolis(int);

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

void playerUpdateRosterHudRequestInput_Metropolis(u8 *p) {
    vaFastDecTimeShort_Metropolis((short *)(p + 9382));
    vaFastDecTimeShort_Metropolis((short *)(p + 9384));
    if ((readPlayerStateByte(p + 6628) ^ 0x37) == 0) {
        return;
    }
    if (*(int *)(p + 9500) != 0) {
        return;
    }
    if (p[6668] != 0) {
        return;
    }
    if (D_003A18A0[*(int *)(p + 9540)].active != 0) {
        return;
    }
    if (padGetPressedMask_Metropolis(*(void **)(p + 9524)) & 0x10) {
        *(short *)(p + 9382) = 20;
    }
    if (*(short *)(p + 9382) != 0) {
        if (padGetReleasedMask_Metropolis(*(void **)(p + 9524)) & 0x10) {
            p[9386] = 1;
            uiMarkPlayerRosterSlotDirty_Metropolis(p[9417]);
            if (*(short *)(p + 9384) == 0) {
                *(short *)(p + 9384) = 20;
            }
        }
    }
}
