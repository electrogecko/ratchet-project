// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

extern int soundPlayIndexedGlobalVariant_Metropolis(unsigned, int, int, int, int, int);

void playerPlayIndexedAnimVariantSound_Metropolis(unsigned char *player, unsigned sound,
                                                     int variant, int enabled, int frames)
{
    register int which __asm__("$10") = variant;
    register int time __asm__("$9") = frames;

    if (enabled) {
        int alt = *(int *)(player + 1184) && *(int *)(player + 1224) == 14;
        register int scaled __asm__("$2") = (int)((unsigned)time << 10);

        soundPlayIndexedGlobalVariant_Metropolis(sound, which, alt, 0,
                                                 *(int *)(player + 9508), scaled / 30);
    }
}
