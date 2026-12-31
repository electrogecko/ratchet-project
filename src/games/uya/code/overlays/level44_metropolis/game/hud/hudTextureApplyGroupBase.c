// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { int pad[5], palettes[8], textures[8], unused[8], base[8]; } Groups;
typedef struct { int address; short page; unsigned char w, h; } Entry;

extern Groups *D_00248378;
extern Entry *D_00248384, *D_00248388;

void hudTextureApplyGroupBase_Metropolis(int group, unsigned address)
{
    int i, first, end;
    int *bases = D_00248378->base;
    int *slot = bases + group;

    if (*slot)
        return;
    address = (address + 15) & ~15;
    *slot = address;

    first = group ? D_00248378->palettes[group - 1] : 0;
    end = D_00248378->palettes[group];
    for (i = first; i < end; i++) {
        (*(volatile int *)&D_00248388[i].address) &= 0x7fffffff;
        D_00248388[i].address += address;
    }

    first = group ? D_00248378->textures[group - 1] : 0;
    end = D_00248378->textures[group];
    for (i = first; i < end; i++) {
        (*(volatile int *)&D_00248384[i].address) &= 0x7fffffff;
        D_00248384[i].address += address;
    }
}
