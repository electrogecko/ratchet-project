// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];
typedef struct {
    Matrix basis, view, projection, screen, scaled;
    Vector position, unused, axis[3];
} Camera;
typedef struct {
    Matrix pad[3], view, projection, screen;
    Vector gap[2], offset, unused, scale;
} Render;
extern unsigned char D_00241477;
extern Vector D_00249FF0;
extern Vector D_00249FE0[3];
extern Matrix D_00259A40;
extern Matrix D_00259C00;
extern void vecCross_Metropolis(float *, float *, float *);
extern void matrixMultiply4x4_Metropolis(Matrix, Matrix, Matrix);
extern void vecScale3_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);

void renderRefreshCameraBasisVectors_Metropolis(void)
{
    Matrix axes;
    Camera *cam;
    Render *render;

    if (D_00241477)
        vecCross_Metropolis(D_00249FF0,
            (float *)((unsigned)D_00249FF0 + 16), (float *)((unsigned)D_00249FF0 - 16));

    {
        /* Both symbols point to fields inside the active camera and render records. */
        register Vector *axis __asm__("$18") = D_00249FE0;
        register Matrix *view __asm__("$19") = &D_00259A40;

        cam = (Camera *)((unsigned)axis - 352);
        render = (Render *)((unsigned)view - 192);
        *(UyaQuadword *)axes[0] = *(UyaQuadword *)axis[0];
        *(UyaQuadword *)axes[1] = *(UyaQuadword *)axis[1];
        *(UyaQuadword *)axes[2] = *(UyaQuadword *)axis[2];
    }

    cam->basis[0][0] = -axes[1][0];
    cam->basis[1][0] = -axes[1][1];
    cam->basis[2][0] = -axes[1][2];
    cam->basis[0][1] = -axes[2][0];
    cam->basis[1][1] = -axes[2][1];
    cam->basis[2][1] = -axes[2][2];
    cam->basis[0][2] = axes[0][0];
    cam->basis[1][2] = axes[0][1];
    cam->basis[2][2] = axes[0][2];
    cam->basis[3][3] = 1.f;
    cam->basis[3][0] = 0;
    cam->basis[3][1] = 0;
    cam->basis[3][2] = 0;
    cam->basis[0][3] = 0;
    cam->basis[1][3] = 0;
    cam->basis[2][3] = 0;

    matrixMultiply4x4_Metropolis(cam->view, render->view, cam->basis);
    matrixMultiply4x4_Metropolis(cam->projection, render->projection, cam->basis);

    /* Apply the per-row homogeneous offset before screen scaling. */
    cam->projection[0][0] += cam->projection[0][3] * render->offset[0];
    cam->projection[0][1] += cam->projection[0][3] * render->offset[1];
    cam->projection[0][2] += cam->projection[0][3] * render->offset[2];
    cam->projection[1][0] += cam->projection[1][3] * render->offset[0];
    cam->projection[1][1] += cam->projection[1][3] * render->offset[1];
    cam->projection[1][2] += cam->projection[1][3] * render->offset[2];
    cam->projection[2][0] += cam->projection[2][3] * render->offset[0];
    cam->projection[2][1] += cam->projection[2][3] * render->offset[1];
    cam->projection[2][2] += cam->projection[2][3] * render->offset[2];
    cam->projection[3][0] += cam->projection[3][3] * render->offset[0];
    cam->projection[3][1] += cam->projection[3][3] * render->offset[1];
    cam->projection[3][2] += cam->projection[3][3] * render->offset[2];

    matrixMultiply4x4_Metropolis(cam->screen, render->screen, cam->basis);
    vecScale3_Metropolis(cam->scaled[0], render->screen[0], render->scale[0]);
    vecScale3_Metropolis(cam->scaled[1], render->screen[1], render->scale[1]);
    *(UyaQuadword *)cam->scaled[2] = *(UyaQuadword *)render->screen[2];
    *(UyaQuadword *)cam->scaled[3] = *(UyaQuadword *)render->screen[3];
    matrixMultiply4x4_Metropolis(cam->scaled, cam->scaled, cam->basis);

    *(UyaQuadword *)D_00259C00[0] = *(UyaQuadword *)cam->basis[0];
    *(UyaQuadword *)D_00259C00[1] = *(UyaQuadword *)cam->basis[1];
    *(UyaQuadword *)D_00259C00[2] = *(UyaQuadword *)cam->basis[2];
    vecScale_Metropolis(D_00259C00[3], cam->position, 1024.f);
    D_00259C00[3][3] = 1024.f;
}
