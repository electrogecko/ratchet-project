// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern unsigned char D_001FE1A0[];
extern void soundStopHandle_Metropolis(unsigned int handle);

void playerStopLoopingMobySoundSlots_Metropolis(unsigned char *player)
{
    int i;
    register int offset __asm__("$19") = 0;
    unsigned char *ptr = player + 9216;

    /* Nine handles are followed by nine optional owner pointers. */
    for (i = 8; i >= 0; ptr += 4, --i, offset += 4) {
        unsigned char *slot;
        void *owner = *(void **)(ptr + 36);
        unsigned char *handles;
        int handle;

        if (owner) {
            handle = *(int *)ptr;
            handles = player + 9216;
            if (handle == -1)
                goto clear;
            slot = D_001FE1A0 + handle * 128;
            if (*(void **)(slot + 220) != owner)
                goto clear;
            if (!slot[208])
                goto clear;
        } else {
            int other = *(int *)ptr;
            handles = player + 9216;
            if (other == -1)
                goto clear;
            slot = D_001FE1A0 + other * 128;
            if (*(void **)(slot + 220) != *(void **)(player + 9508) || !slot[208])
                goto clear;
            handle = other;
        }
        soundStopHandle_Metropolis(handle);
clear:
        *(int *)(handles + offset) = -1;
        /* Keep the base separate from the indexed clear. */
        __asm__ ("" : : "r"(handles));
    }
}
