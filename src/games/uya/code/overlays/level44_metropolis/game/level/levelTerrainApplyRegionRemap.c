// shelf-compile-profile: g8_opt_stack_eeas_loop6_g1
// shelf-hoist-only: D_001DD794 D_001DD790

typedef struct {
    char pad[58];
    short region;
    int flags;
} Tile;

typedef struct {
    char pad[20];
    unsigned short *table;
    int extra, enabled;
} Region;

extern Region D_00264E80;
extern int D_001DD794;
extern Tile *D_001DD790;

void levelTerrainApplyRegionRemap_Metropolis(void)
{
    register Region *region __asm__("$2") = &D_00264E80;
    register int count __asm__("$3");

    if (!region->enabled) {
        short *field;

        count = D_001DD794;
        if (count > 0) {
            field = &D_001DD790->region;

            do {
                *field = 0x7f80;
                field = (short *)((char *)field + sizeof(Tile));
            } while (--count);
        }
    } else {
        Tile *tile = D_001DD790;
        count = D_001DD794;
        if (count > 0) {
            Region *map = region;
            int n = count;

            do {
                tile->region = map->table[tile->region];
                ++tile;
            } while (--n);
        }
    }
}
