typedef unsigned long u64;

typedef struct {
    char pad[576];
    int x, y, z, w;
    int r, g, b;
} State;

extern State D_00259980;
extern int *D_00249150;
extern char D_001A42E0[], D_001A4250[];
extern u64 D_00241330[];
extern void memCopy_Metropolis(void *, void *, int);
extern void vaVU0_addGSRegister_Metropolis(int, u64);

void renderEmitBaseVu1GsState_Metropolis(void)
{
    D_00249150[0] = 0x30000013;
    D_00249150[1] = (int)D_001A42E0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000013;
    D_00249150 += 4;

    D_00249150[0] = 0x30000009;
    D_00249150[1] = (int)D_001A4250;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000009;
    D_00249150 += 4;

    D_00249150[0] = 0x10000003;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000003;
    D_00249150 += 4;

    /* Both GS contexts use the same packed scissor rectangle. */
    D_00241330[2] = D_00259980.x | ((u64)D_00259980.y << 16) |
        ((u64)D_00259980.z << 32) | ((u64)D_00259980.w << 48);
    D_00241330[4] = D_00259980.x | ((u64)D_00259980.y << 16) |
        ((u64)D_00259980.z << 32) | ((u64)D_00259980.w << 48);
    memCopy_Metropolis(D_00249150, D_00241330, 48);
    D_00249150 += 12;

    vaVU0_addGSRegister_Metropolis(61,
        D_00259980.r | ((u64)D_00259980.g << 8) | ((u64)D_00259980.b << 16));
    vaVU0_addGSRegister_Metropolis(81, 0);
}
