#include "metropolis_dynamic_model.h"

extern int gfxEmitDynamicModelOpaqueTriangles_Metropolis(int, void *, void *, void *, int);
extern int D_00245D30;
extern char D_001A4480[], D_001A44F0[];

void gfxDrawDynamicModelOpaqueList_Metropolis(ModelList *list)
{
    register Segment *segment __asm__("$16");
    unsigned char *culled;
    int i;
    int last;
    int drawn;
    int flag;

    if (!list->count)
        return;

    /* The last 256 bytes of scratchpad hold the per-segment cull flags. */
    gfxCullDynamicModelSegments_Metropolis(list->segments, list->count, (unsigned char *)0x70003f00);
    gfxPrepareDynamicModelVuTransform_Metropolis();
    flag = (list->flags >> 1) & 1;

    segment = list->segments;
    culled = (unsigned char *)0x70003f00;
    drawn = 0;

    D_00249150[0] = 0x30000007;
    D_00249150[2] = 0;
    {
        register unsigned int *packet __asm__("$3") = D_00249150;
        packet[3] = 0x50000007;
    }
    if (flag)
        D_00249150[1] = (unsigned int)D_001A44F0;
    else
        D_00249150[1] = (unsigned int)D_001A4480;
    D_00249150 += 4;

    last = -1;
    for (i = 0; i < list->count; i++, segment++, culled++) {
        if (!*culled) {
            char *data = segment->data;
            char *attributes = data + segment->attributeOffset;
            char *vertices = data + segment->vertexOffset;
            char *indices = data + segment->indexOffset;

            if (!gfxTransformDynamicModelVertices_Metropolis(vertices, (void *)0x70000000,
                                                            segment->vertices)) {
                last = gfxEmitDynamicModelOpaqueTriangles_Metropolis(
                    segment->triangles, attributes, indices, (void *)0x70000000, last);
                drawn = 1;
            }
        }
    }

    if (flag && drawn)
        D_00245D30 |= 4;
}
