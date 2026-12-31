// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int *D_00249150;
extern char D_002292F0[], D_00229440[];

void renderQueueBlendStatePreset_Metropolis(int preset)
{
    if (!D_00249150)
        return;

    D_00249150[0] = 0x30000015;
    if (preset == 0)
        D_00249150[1] = (int)D_002292F0;
    else
        D_00249150[1] = (int)D_00229440;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000015;
    D_00249150 += 4;
}
