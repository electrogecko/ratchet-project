#ifndef UYA_METROPOLIS_DYNAMIC_MODEL_H
#define UYA_METROPOLIS_DYNAMIC_MODEL_H

typedef struct {
    float bounds[4];
    char *data;
    short vertices, triangles, vertexOffset, indexOffset, attributeOffset, pad;
} Segment;

typedef struct {
    short count;
    unsigned short flags;
    int reserved[3];
    Segment segments[0];
} ModelList;

extern unsigned int *D_00249150;
extern void gfxCullDynamicModelSegments_Metropolis(Segment *, int, unsigned char *);
extern void gfxPrepareDynamicModelVuTransform_Metropolis(void);
extern int gfxTransformDynamicModelVertices_Metropolis(void *, void *, int);

#endif
