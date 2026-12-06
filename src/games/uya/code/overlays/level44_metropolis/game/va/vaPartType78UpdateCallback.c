/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
#define NULL 0

extern s32 vaFastDecTimeShort_Metropolis(void *);
extern void vaDeletePart_Metropolis(void *);

void vaPartType78UpdateCallback_Metropolis(u8 *part) {
    u8 *sub = part + 0x30;
    if (sub != NULL) {
        if (vaFastDecTimeShort_Metropolis(part + 0xA) != 0) {
            vaDeletePart_Metropolis(part);
        } else {
            void (**vt)(u8 *, u8 *) = *(void (***)(u8 *, u8 *))(sub + 4);
            vt[5](part, sub);
        }
    }
}
