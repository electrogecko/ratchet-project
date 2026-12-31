typedef struct { unsigned tag, data, channel, count; } Packet;

typedef struct {
    int count, clip;
    float depth, radius, translation[4], axis[4];
} Group;

typedef struct {
    char gap[336];
    unsigned short width, height;
} Display;

extern unsigned *D_00249150;
extern char D_001A41E0[], D_003B7E20[];
extern Display D_00228700;
extern float D_00248F54, D_00248F50;
extern unsigned char D_00241477;
extern int D_001DD6D0, D_001D8660, D_001FC5D0[];
extern volatile int D_00243EF4;
extern void gfxEmitOverlayFullscreenMask_Metropolis(void);
extern void gfxOverlayBuildShapeBasisFromVector_Metropolis(float *, float);
extern Group *gfxOverlayBuildShapeRecordVertices_Metropolis(Group *);
extern void gfxOverlayTranslateShapeVertices_Metropolis(float *, float *);
extern int gfxProjectOverlayShapeWithClipTest_Metropolis(void *, int);
extern void gfxProjectOverlayShapeNoClip_Metropolis(void *, int);
extern void gfxEmitOverlayShapeEdgeStrip_Metropolis(int, int);
extern void gfxEmitOverlayShapeClippedStrip_Metropolis(int);
extern void gfxEmitOverlayShapeStripUnclipped_Metropolis(int, int);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void gfxEmitOverlayFullscreenRestore_Metropolis(int);

void gfxDrawOverlayShapePacketList_Metropolis(Group *cursor)
{
    Packet *header;
    int front, back, count;
    register Group *group __asm__("$17") = cursor;

    gfxEmitOverlayFullscreenMask_Metropolis();

    D_00249150[0] = 0x30000007;
    D_00249150[1] = (unsigned)D_001A41E0;
    D_00249150[2] = 0x13000000;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;
    D_00249150[0] = 0x30000003;
    D_00249150[1] = (unsigned)D_003B7E20;
    D_00249150[2] = 0x13000000;
    D_00249150[3] = 0x50000003;
    D_00249150 += 4;

    D_00248F50 = ((short)D_00228700.width >> 1) - 2048;
    D_00248F54 = ((short)D_00228700.height >> 1) - 2048;

    /* Reserve the strip header until the emitted length is known. */
    header = (Packet *)D_00249150;
    D_00249150 += 4;
    if (D_00241477) {
        back = 1;
        front = 2;
    } else {
        back = 2;
        front = 1;
    }

    if (cursor->count) {
        do {
            float near[4], far[4];
            int i;

            cursor++;
            gfxOverlayBuildShapeBasisFromVector_Metropolis(group->axis, 1000.f);
            far[0] = near[0] = group->translation[0];
            far[1] = near[1] = group->translation[1];
            far[2] = near[2] = group->translation[2];
            near[3] = -group->depth - group->radius;
            far[3] = -group->depth + group->radius;

            for (i = 0; i < group->count; i++) {
                int mask;

                cursor = gfxOverlayBuildShapeRecordVertices_Metropolis(cursor);
                gfxOverlayTranslateShapeVertices_Metropolis(near, far);
                if (group->clip)
                    mask = gfxProjectOverlayShapeWithClipTest_Metropolis((void *)0x70000000, D_001DD6D0);
                else {
                    gfxProjectOverlayShapeNoClip_Metropolis((void *)0x70000000, D_001DD6D0);
                    mask = 0;
                }

                if (mask) {
                    gfxEmitOverlayShapeEdgeStrip_Metropolis(front, D_00243EF4);
                    gfxEmitOverlayShapeEdgeStrip_Metropolis(back, D_001D8660);
                    if (mask & 32)
                        gfxEmitOverlayShapeClippedStrip_Metropolis(D_001D8660);
                } else {
                    gfxEmitOverlayShapeStripUnclipped_Metropolis(front, D_00243EF4);
                    gfxEmitOverlayShapeStripUnclipped_Metropolis(back, D_001D8660);
                }
            }

            /* Keep the advanced record pointer for the next count test. */
            group = cursor;
            __asm__("" : : "r"(group));
        } while (group->count);
    }

    count = (Packet *)D_00249150 - header - 1;
    if (count > 0) {
        header->tag = 0x10000000 | count;
        header->data = 0;
        header->channel = 0;
        header->count = 0x50000000 | count;
    } else {
        D_00249150 -= 4;
    }

    vaVU0_addGSRegister_Metropolis(76, 0x80000 | (D_001FC5D0[1] >> 13));
    vaVU0_addGSRegister_Metropolis(66, 0x2000000064UL);
    gfxEmitOverlayFullscreenRestore_Metropolis(0);
    vaVU0_addGSRegister_Metropolis(71, 0x5360B);
    vaVU0_addGSRegister_Metropolis(66, 0x8000000044UL);
}
