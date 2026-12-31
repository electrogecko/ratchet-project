#include "metropolis_dynamic_model.h"

extern void gfxEmitDynamicModelAlphaTriangles_Metropolis(int, void *, void *, void *);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern int D_001FC5D0[];
extern char D_001A4410[];

void gfxDrawDynamicModelAlphaList_Metropolis(ModelList *list)
{
    Segment *segment;
    unsigned char *culled;
    int i;

    if (!list->count)
        return;

    /* The last 256 bytes of scratchpad hold the per-segment cull flags. */
    gfxCullDynamicModelSegments_Metropolis(list->segments, list->count, (unsigned char *)0x70003f00);
    gfxPrepareDynamicModelVuTransform_Metropolis();

    segment = list->segments;
    culled = (unsigned char *)0x70003f00;

    D_00249150[0] = 0x30000007;
    D_00249150[1] = (unsigned int)D_001A4410;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000007;
    D_00249150 += 4;

    for (i = 0; i < list->count; i++, segment++, culled++) {
        if (!*culled) {
            char *data = segment->data;
            char *attributes = data + segment->attributeOffset;
            char *vertices = data + segment->vertexOffset;
            char *indices = data + segment->indexOffset;

            if (!gfxTransformDynamicModelVertices_Metropolis(vertices, (void *)0x70000000,
                                                            segment->vertices)) {
                gfxEmitDynamicModelAlphaTriangles_Metropolis(
                    list->segments[i].triangles, attributes, indices, (void *)0x70000000);
            }
        }
    }

    vaVU0_addGSRegister_Metropolis(71, 0x3180b);
    vaVU0_addGSRegister_Metropolis(78, (D_001FC5D0[2] >> 13) | 0x1000000 | 0x100000000UL);
}
