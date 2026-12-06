/* shelf-compile-profile: opt_stack */

typedef unsigned char u8;
typedef signed int s32;
struct Opts { u8 pad[5]; u8 unk5; };
extern struct Opts D_1A5990;
void soundPlayGlobalDefinition_Metropolis(s32, s32, void *);
void uiTogglePauseVisualSecondaryFlag_Metropolis(s32 arg0) {
    if (arg0 & 0xA040) {
        soundPlayGlobalDefinition_Metropolis(4, 0, (void *)0);
        D_1A5990.unk5 = !D_1A5990.unk5;
    }
}
