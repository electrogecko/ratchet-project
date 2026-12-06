/* shelf-compile-profile: shared */
typedef int s32;

extern s32 D_001D4B78;

s32 levelSceneLoadHasAdvanced_Metropolis(void) {
    if (*(s32 *)0x24040C != 0 && D_001D4B78 >= 2) {
        return 1;
    }
    return 0;
}
