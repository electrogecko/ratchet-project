// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef unsigned char u8;
typedef struct {
    u8 pad[16];
    short dirty;
    u8 pad2[12], flags, pad3;
} TerrainEntry;

extern TerrainEntry *volatile D_00249064;
extern TerrainEntry *D_002490B8[];
extern int *volatile D_002412A0;
extern float *D_0024906C;
extern int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(u8 *, int);
extern void gfxBuildTerrainInstanceTransform_Metropolis(int, int);

void mobyTerrainInstancePlaceOnce_Metropolis(u8 *obj, int group)
{
    int index = terrainInstanceFindNearestFallbackAnyGroup_Metropolis(obj, group);
    if (index != -1) {
        float *matrix = D_0024906C + index * 16;
        TerrainEntry *base;
        int *count;
        register float h __asm__("$f1");
        int i;
        *(unsigned short *)(obj + 52) |= 0x41;
        matrix[12] = *(float *)(obj + 16);
        base = D_00249064;
        h = *(float *)(obj + 20);
        count = D_002412A0;
        matrix[13] = h;
        matrix[14] = *(float *)(obj + 24);
        base[index].dirty = 0x7f80;
        /* Mirror the dirty marker into each additional instance buffer. */
        if (*count > 1) {
            for (i = 1; i < *count; ++i)
                D_002490B8[i][index].dirty = 0x7f80;
        }
        gfxBuildTerrainInstanceTransform_Metropolis(index, 1);
    }
}
