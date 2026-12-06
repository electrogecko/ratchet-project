/* shelf-compile-profile: g8_opt_stack */
typedef short s16;
typedef int s32;

extern s32 D_001D7D28;
extern s32 D_001D7D2C;
extern s16 D_0022582E[8];
extern s32 randomIntRangeInclusive_Metropolis(s32, s32);
extern void trackSetPendingSelection_Metropolis(s32, s32);
extern void trackStartImmediate_Metropolis(s32, s32, s32);

void vaPlayTrackFunc_Metropolis(s32 a0, s32 a1) {
    s32 t;
    D_001D7D28 = a0;
    D_001D7D2C = a1 - a0 + 1;
    t = randomIntRangeInclusive_Metropolis(a0, a1) * 2;
    if (D_0022582E[0] == 4) {
        trackSetPendingSelection_Metropolis(t, -1);
    } else {
        trackStartImmediate_Metropolis(t, 1, 0x400);
    }
}
