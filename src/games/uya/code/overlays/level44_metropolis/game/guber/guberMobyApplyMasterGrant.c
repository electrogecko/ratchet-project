/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern s32 D_1A5E50[];
extern s32 guberMobyShouldAcceptMasterMessage_Metropolis(u8 *moby, s32 a1, s32 a2);
extern struct Master *vaCreateMaster_Metropolis(void *, int);

void guberMobyApplyMasterGrant_Metropolis(u8 *moby, u8 a1, u8 a2) {
    if (guberMobyShouldAcceptMasterMessage_Metropolis(moby, a1, a2) != 0) {
        *(u8 *)(moby + 0x50) = a1;
        if (*(s32 *)(moby + 0x34) != D_1A5E50[2]) {
            *(s32 *)(moby + 0x34) = D_1A5E50[2];
            *(s32 *)(moby + 0x4) = D_1A5E50[2];
            vaCreateMaster_Metropolis(moby, 0);
        }
    }
}
