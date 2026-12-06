/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern void effectMultiTargetLinkDrawSlot_Metropolis(void *slot, s32 a1);

void effectMultiTargetLinkDeferredDraw_Metropolis(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 i;

    for (i = 0; i < *(s32 *)(pvar + 0x2A4); i++) {
        u8 *slot = pvar + i * 0xE0;
        if (*(s32 *)(slot + 0xC0) > 0) {
            effectMultiTargetLinkDrawSlot_Metropolis(slot, *(s32 *)(pvar + 0x2A0));
        }
    }
}
