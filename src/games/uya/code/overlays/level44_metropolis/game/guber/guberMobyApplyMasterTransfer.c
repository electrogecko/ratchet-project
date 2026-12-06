/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern s32 g_family2LocalOwnerHost_Metropolis;
extern void vaDeleteMaster_Metropolis(u8 *moby);
extern void guberMobyQueueMasterGrant_Metropolis(u8 *moby, s32 a1, s32 a2, s32 a3);

void guberMobyApplyMasterTransfer_Metropolis(u8 *moby, s32 a1, u8 a2, u8 a3) {
    if (*(s32 *)(moby + 0x34) == g_family2LocalOwnerHost_Metropolis) {
        vaDeleteMaster_Metropolis(moby);
    }
    guberMobyQueueMasterGrant_Metropolis(moby, a1, a2, a3);
    *(s32 *)(moby + 0x34) = -1;
    *(s32 *)(moby + 0x4) = -1;
}
