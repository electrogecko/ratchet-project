/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern u8 *cameraFindPlayerContextByMode_Metropolis(s32, s32);

void cameraStartCinematicExitTimer_Metropolis(void) {
    u8 *ctx = cameraFindPlayerContextByMode_Metropolis(0, 0x21);
    s32 idx = *(s16 *)(ctx + 0x84);
    u8 *arr = *(u8 **)0x247ED0;
    *(s16 *)(*(u8 **)(arr + idx * 32 + 0x1C) + 0x46) = 0x1E;
}
