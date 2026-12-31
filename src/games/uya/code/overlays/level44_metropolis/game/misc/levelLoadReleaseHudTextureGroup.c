// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct { int data[6]; int offsets[1][2]; } Wad;
extern Wad *D_00240410;
typedef struct { int reserved[29], slots[1]; } Groups;
extern Groups *D_00248378;
extern void assetDecompressWadPayload_Metropolis(char *, unsigned);
void levelLoadReleaseHudTextureGroup_Metropolis(int index, unsigned size)
{
    size = (size + 15) & 0xfffffff0u;
    if (size) assetDecompressWadPayload_Metropolis((char *)(D_00240410->offsets[index+1][0] + (int)D_00240410), size);
    D_00248378->slots[index] = 0;
}

