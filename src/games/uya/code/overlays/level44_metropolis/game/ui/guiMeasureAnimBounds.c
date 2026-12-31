// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D99B0

typedef float Vec[4] __attribute__((aligned(16)));
typedef float Matrix[16] __attribute__((aligned(16)));
typedef union {
    long packed;
    short fields[4];
} Pair;
typedef struct {
    Pair pos;
    long extra;
} Vertex;
typedef struct {
    short count, reserved[3], poses, pad;
    float scale;
    void *vertices;
    int unused[4], compact;
} Anim;

extern unsigned char D_001D99B0;
extern int D_00240480, D_00240484;
extern float D_00259980[];
extern void memClearBlock16_Metropolis(void *, int);
extern void matrixInitIdentity4x4_Metropolis(float *);
extern void guiBuildAnimPoseMatrices_Metropolis(Anim *, Matrix *, float);
extern void vecFromPackedShorts_Metropolis(float *, long);
extern void vecTransformByMatrix4_Metropolis(float *, float *, float *);
extern void vecMin3_Metropolis(float *, float *, float *);
extern void vecMax3_Metropolis(float *, float *, float *);

void guiMeasureAnimBounds_Metropolis(Anim *anim, float *width, float *height,
                                     float sx, float sy, float time)
{
    Matrix screen;
    Vec min, max;
    union {
        Vec pos;
        int xy[4];
        long packed;
    } point;
    Matrix *poses;

    if (D_001D99B0) {
        sx *= anim->scale * 1.18f;
        sy *= anim->scale * 1.126f;
    } else {
        sx *= anim->scale;
        sy *= anim->scale;
    }

    memClearBlock16_Metropolis(screen, 64);
    poses = (Matrix *)0x70002000;
    screen[0] = ((D_00240480 >> 1) / D_00259980[44]) * sx;
    screen[9] = -((D_00240484 >> 1) / D_00259980[45]) * sy;
    /* Index -1 selects the identity immediately before the pose array. */
    matrixInitIdentity4x4_Metropolis(poses[-1]);
    if (anim->poses)
        guiBuildAnimPoseMatrices_Metropolis(anim, poses, time);

    min[0] = 100000.f;
    min[1] = 1000000.f;
    max[0] = -100000.f;
    max[1] = -1000000.f;

    if (!anim->compact) {
        Vertex *v = anim->vertices;
        int i;

        for (i = 0; i < anim->count; i++, v++) {
            vecFromPackedShorts_Metropolis(point.pos, v->pos.packed);
            point.pos[3] = 1.f;
            vecTransformByMatrix4_Metropolis(point.pos, point.pos,
                                             poses[v->pos.fields[3]]);
            vecTransformByMatrix4_Metropolis(point.pos, point.pos, screen);
            vecMin3_Metropolis(min, min, point.pos);
            vecMax3_Metropolis(max, max, point.pos);
        }
    } else {
        int *v = anim->vertices;
        Vec p;
        int i;

        for (i = 0; i < anim->count; i++, v++) {
            int index;

            point.xy[0] = (int)((unsigned)*v << 18) >> 16;
            point.xy[1] = (int)((unsigned)*v << 4) >> 16;
            index = *v >> 28;
            vecFromPackedShorts_Metropolis(p, point.packed);
            p[3] = 1.f;
            vecTransformByMatrix4_Metropolis(p, p, poses[index]);
            vecTransformByMatrix4_Metropolis(p, p, screen);
            vecMin3_Metropolis(min, min, p);
            vecMax3_Metropolis(max, max, p);
        }
    }

    *width = (max[0] - min[0]) * .0625f;
    *height = (max[1] - min[1]) * .0625f;
}
