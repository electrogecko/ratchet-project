/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_003B6310[];
extern void hudNotifyActivateSlot_Metropolis(void *);

s32 hudNotifyUpdateSlots_Metropolis(s32 arg0) {
    u8 *s0 = D_003B6310;
    s32 s1 = 0;

    do {
        if ((*(s32 *)(s0 + 4) & 0x10) || *(s32 *)0x248364 != 0) {
            if (*(s32 *)(s0 + 0x7C) < 0xA) {
                *(s32 *)(s0 + 0x7C) = 0xA;
            }
        }
        if (*(s32 *)(s0 + 0x7C) > 0 && --(*(s32 *)(s0 + 0x7C)) > 0) {
            s1++;
            if (*(s32 *)(s0 + 0x6C) < 0x1E) {
                *(s32 *)(s0 + 0x6C) += 1;
            }
        } else {
            if (*(s32 *)(s0 + 0x6C) >= -5) {
                *(s32 *)(s0 + 0x6C) -= 1;
            }
        }
        if (*(s32 *)(s0 + 0x68) != 0 && *(s32 *)(s0 + 0x6C) == -6) {
            hudNotifyActivateSlot_Metropolis(s0);
        }
        if (arg0 != 0) {
            void (*fn)(void *) = *(void (**)(void *))(s0 + 0x14);
            if (fn != 0) {
                fn(s0);
            }
        }
        s0 += 0x90;
    } while ((s32)s0 < (s32)(D_003B6310 + 0x750));

    return s1;
}
