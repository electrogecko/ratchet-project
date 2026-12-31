// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001DD8E4

typedef struct {
    int x, y, z;
    unsigned short width, height;
} Bounds;

typedef struct {
    float x, y;
    char pad[22];
    unsigned short mask;
    char rest[4464];
} Volume;

extern Bounds *D_001DD8E4;
extern Volume *D_00249170;
extern int D_00249178;
extern float D_00245088, D_0024508C, D_00245090, D_00245094;

int worldFindContainingVolumeMask_Metropolis(float x, float y, float z)
{
    int px = (int)(x * 1024.0f);
    int py = (int)(y * 1024.0f);
    int pz = (int)(z * 1024.0f);
    Bounds *bounds = D_001DD8E4;
    int i;

    for (i = 0; i < D_00249178; i++, bounds++) {
        if (px >= bounds->x && py >= bounds->y && pz >= bounds->z &&
            px < bounds->x + bounds->width && py < bounds->y + bounds->height &&
            pz < bounds->z + 2048) {
            Volume *volume = &D_00249170[i];
            int u = (int)((x - (volume->x + D_00245088)) / D_00245090);
            int v = (int)((y - (volume->y + D_0024508C)) / D_00245094);
            int bit = 1 << (((u >> 2) & 3) | (v & 12));

            if (volume->mask & bit)
                return i;
        }
    }
    return -1;
}
