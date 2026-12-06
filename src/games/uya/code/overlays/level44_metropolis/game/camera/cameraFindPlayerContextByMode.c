/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
#define NULL 0

extern u8 D_24B2D0[];

void *cameraFindPlayerContextByMode_Metropolis(s32 idx, s32 mode) {
    u8 *p = idx * 0x2100 + D_24B2D0;
    s32 i;
    for (i = 0; i < 0x30; i++, p += 0xB0) {
        if (*(s16 *)(p + 0x86) == mode) {
            return p;
        }
    }
    return NULL;
}
