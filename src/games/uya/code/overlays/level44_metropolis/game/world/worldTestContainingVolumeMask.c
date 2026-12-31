// shelf-compile-profile: g8_opt_stack_fpu2_vectorpair_ps2eeas_g8
// shelf-hoist-only: D_001D97D8

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float heights[16][16];
    char pad[128];
    float top[16], right[16];
    char pad1[140];
    float corner;
    char pad2[48];
} Layer;

typedef struct {
    float x, y, z;
    char pad[68];
    Layer layers[3];
} Volume;

extern Volume *D_00249170;
extern int D_001D97D8;
extern float D_00245088, D_0024508C, D_00245090, D_00245094;
extern int worldFindContainingVolumeMask_Metropolis(float, float, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

int worldTestContainingVolumeMask_Metropolis(float x, float y, float z, float *height, float *normal)
{
    int id = worldFindContainingVolumeMask_Metropolis(x, y, z);
    Volume *volume;
    int column, row;
    float dx, dy, u, v, a, b, c, d;

    if (id < 0)
        return 0;

    volume = &D_00249170[id];
    dx = x - (volume->x + D_00245088);
    dy = y - (volume->y + D_0024508C);
    column = (int)(dx / D_00245090);
    row = (int)(dy / D_00245094);
    u = (dx - column * D_00245090) / D_00245090;
    v = (dy - row * D_00245094) / D_00245094;

    /* Border samples live outside the 16 by 16 height array. */
    a = volume->layers[D_001D97D8].heights[row][column];
    if (column == 15)
        b = volume->layers[D_001D97D8].right[row];
    else
        b = volume->layers[D_001D97D8].heights[row][column + 1];
    if (row == 15)
        c = volume->layers[D_001D97D8].top[column];
    else
        c = volume->layers[D_001D97D8].heights[row + 1][column];
    if (column == 15) {
        if (row == 15)
            d = volume->layers[D_001D97D8].corner;
        else
            d = volume->layers[D_001D97D8].right[row + 1];
    } else {
        if (row == 15)
            d = volume->layers[D_001D97D8].top[column + 1];
        else
            d = volume->layers[D_001D97D8].heights[row + 1][column + 1];
    }

    if (height) {
        float low = a + (b - a) * u;
        float high = c + (d - c) * u;
        *height = low + (high - low) * v + volume->z;
    }

    {
        register float *out __asm__("$4") = normal;

        if (normal) {
            Vector vx, vy;
            register float slope __asm__("$f1");

            vx[0] = D_00245090;
            vx[1] = 0;
            slope = b - a;
            vx[2] = slope;
            vx[3] = 1;
            vy[0] = 0;
            vy[1] = D_00245094;
            vy[2] = c - a;
            vy[3] = 1;
            vecCross_Metropolis(out, vx, vy);
            vecNormalizeToLength_Metropolis(normal, normal, 1.0f);
        }
    }
    return 1;
}
