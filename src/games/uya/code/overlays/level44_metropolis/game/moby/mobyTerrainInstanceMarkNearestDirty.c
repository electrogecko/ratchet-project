typedef unsigned char u8;
typedef struct {
    u8 pad[16];
    short dirty;
    u8 pad2[12], flags, pad3;
} TerrainEntry;

extern TerrainEntry *D_00249064;
extern TerrainEntry *D_002490B8[];
extern int *D_002412A0;
extern int terrainInstanceFindNearestInGroup_Metropolis(u8 *, int);
extern int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(u8 *, int);

void mobyTerrainInstanceMarkNearestDirty_Metropolis(u8 *obj, int group)
{
    int index = terrainInstanceFindNearestInGroup_Metropolis(obj, group);

    if (index == -1)
        index = terrainInstanceFindNearestFallbackAnyGroup_Metropolis(obj, group);
    if (index >= 0) {
        D_00249064[index].flags |= 4;
        if (*D_002412A0 > 1) {
            int i;
            for (i = 1; i < *D_002412A0; ++i)
                D_002490B8[i][index].flags = D_00249064[index].flags;
        }
        D_00249064[index].dirty = 0x7f80;
        if (*D_002412A0 > 1) {
            int j;
            for (j = 1; j < *D_002412A0; ++j)
                D_002490B8[j][index].dirty = 0x7f80;
        }
    }
}
