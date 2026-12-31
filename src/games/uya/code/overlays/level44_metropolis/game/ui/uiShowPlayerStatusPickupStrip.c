// shelf-compile-profile: g32_opt_stack_eeas_loop6_g32
// shelf-hoist-only: D_001D7F90

extern int uiSelectActiveGroup_Metropolis(int group);
extern int vaWidgetSetVisible_Metropolis(int id, int visible);
extern int vaWidgetSetTexture_Metropolis(int id, int texture);
extern int vaWidgetSetColor_Metropolis(int id, int color);

typedef struct {
    unsigned char unused[18];
    unsigned short image;
    unsigned char pad[108];
} Entry;

extern Entry D_003BA090[];
extern int D_001D7F90[4];

void uiShowPlayerStatusPickupStrip_Metropolis(int *values, int group)
{
    int textures[9];
    unsigned char red[9];
    int count = 0;
    int scan, first, last;

    for (scan = 0; scan < 16 && count < 9; scan++) {
        if (values[scan]) {
            textures[count] = D_003BA090[scan].image;
            red[count] = values[scan] == 2;
            count++;
        }
    }

    if (count) {
        int i, k;

        uiSelectActiveGroup_Metropolis(group);
        for (i = 0; i < 17; i++)
            vaWidgetSetVisible_Metropolis(0x2001B + i, 0);
        vaWidgetSetVisible_Metropolis(0x20019, count & 1);
        vaWidgetSetVisible_Metropolis(0x2001A, (count ^ 1) & 1);

        /* Center the pickups in alternating slots. */
        first = 9 - count;
        last = count + 7;
        for (k = first; k <= last; k += 2) {
            int slot;
            int id = 0x2001B + k;

            vaWidgetSetVisible_Metropolis(id, 1);
            slot = (k - first) >> 1;
            vaWidgetSetTexture_Metropolis(id, textures[slot]);
            if (red[slot])
                vaWidgetSetColor_Metropolis(id, 0x70D04040);
            else
                vaWidgetSetColor_Metropolis(id, 0x706EC8FF);
        }
        D_001D7F90[group] = 120;
    }
}
