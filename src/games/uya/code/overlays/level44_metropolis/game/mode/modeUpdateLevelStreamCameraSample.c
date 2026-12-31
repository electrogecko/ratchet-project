// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    float pos[3];
    unsigned char id, pad[3];
    Vector angles;
} Sample;
typedef struct {
    char pad[56];
    int index;
    char pad1[40];
    Sample *samples;
} Stream;
typedef struct {
    Vector pos, pad[55], axes[3];
} Camera;
typedef struct {
    char pad[176];
    float projection;
} View;

extern Stream D_00259180;
extern View D_00259980;
extern Camera D_0024A040;
extern Vector D_0024A060[];
extern unsigned char D_00241471;
extern float D_00242B18, D_00242B1C;
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void func_13D5C0(Vector *);
extern void func_13D708(Vector *, Vector *, float);
extern void func_13D7B0(Vector *, Vector *, float);
extern void func_13D660(Vector *, Vector *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void cameraApplyPerViewImpulseOffset_Metropolis(int, float *, int);
extern void cameraBuildViewMatrixForSlot_Metropolis(int);

int modeUpdateLevelStreamCameraSample_Metropolis(void)
{
    Stream *stream = &D_00259180;
    View *view = &D_00259980;
    Sample *sample = &stream->samples[stream->index];
    float *angles = sample->angles;
    int id = sample->id;
    Vector matrix[4], offset;
    Camera *cam;
    Vector *impulse;

    view->projection = angles[3];
    if (D_00241471)
        view->projection *= D_00242B18;
    renderRefreshProjectionScalars_Metropolis();

    cam = &D_0024A040;
    *(UyaQuadword *)cam->pos = *(UyaQuadword *)sample->pos;
    func_13D5C0(matrix);
    func_13D708(matrix, matrix, angles[0]);
    func_13D7B0(matrix, matrix, angles[1]);
    func_13D660(matrix, matrix, angles[2]);

    cam->axes[0][0] = -matrix[2][0];
    cam->axes[1][0] = -matrix[0][0];
    cam->axes[2][0] = matrix[1][0];
    cam->axes[0][1] = -matrix[2][1];
    cam->axes[1][1] = -matrix[0][1];
    cam->axes[2][1] = matrix[1][1];
    cam->axes[0][2] = -matrix[2][2];
    cam->axes[1][2] = -matrix[0][2];
    cam->axes[2][2] = matrix[1][2];

    if (D_00241471 && D_00242B1C != 0.0f) {
        *(UyaQuadword *)offset = *(UyaQuadword *)cam->axes[0];
        vecNormalizeToLength_Metropolis(offset, offset, D_00242B1C);
        {
            register UyaQuadword pos __asm__("vf1");
            __asm__ ("lqc2 %0,%1" : "=j"(pos) : "m"(D_0024A040.pos[0]));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(pos) : "j"(loadVector(offset)));
            __asm__ ("sqc2 %1,%0" : "=m"(D_0024A040.pos) : "j"(pos));
        }
    }

    impulse = D_0024A060;
    cameraApplyPerViewImpulseOffset_Metropolis(0, impulse[0], 0);
    cameraApplyPerViewImpulseOffset_Metropolis(0, impulse[1], 1);
    cameraApplyPerViewImpulseOffset_Metropolis(0, impulse[2], 2);
    cameraBuildViewMatrixForSlot_Metropolis(0);
    return id;
}
