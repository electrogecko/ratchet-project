// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16
// shelf-hoist-only: D_001DC598

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[16];
    Vector pos;
    char gap[138];
    short oclass;
    char skip[20];
    Vector matrix[3];
} Moby;
typedef struct {
    char pad[720];
    Moby *owner;
    char gap[40];
    short type;
} Vehicle;
typedef struct {
    char pad[9508];
    Moby *moby;
    Vehicle *vehicle;
} Player;
typedef struct {
    Vector offset;
    float length;
} Anchor;
typedef struct {
    char pad[112];
    Anchor anchor;
    float height, a, b;
} State;
typedef struct {
    Vector matrix[3], pos;
    char pad[48];
    State *state;
    char gap[16];
    short id;
    char tail[14];
    int index;
} Camera;
typedef struct {
    char pad[32];
    Moby *target[4];
    char skip[16];
    float side[4], rate[4];
    char gap[64];
    float fov[4];
    char tail[48];
    float height[4], delta[4];
} Script;
extern struct { char pad[28]; Script *script; } *D_00247ED0;
extern Vector D_0039C920[];
extern float D_001DC598[4];
extern struct {
    char pad[24];
    Moby *moby;
    int unused;
    Vector point, corrected;
} D_0025BA00;
extern Player *vaGetMissionDef_Metropolis(int);
extern float vecLength_Metropolis(float *);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecTransformByMatrix4_Metropolis(float *, float *, Vector *);
extern struct Info { char pad[16]; float height; } *mobyGetPVarStateObject_Metropolis(Moby *);
extern int vaCollLineFix_Metropolis(float *, float *, int, Moby *, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollsphereFix_Metropolis(float *, float, int, Moby *);
extern float vecLength3_Metropolis(float *);
extern void vecCross_Metropolis(float *, float *, float *);

void cameraUpdatePlayerAnchorCollisionFrame_Metropolis(Camera *cam)
{
    int index = cam->index;
    Vector matrix[4], delta, origin, up;
    Player *player;
    State *state;
    Script *script;
    Anchor *anchor;
    float *height;
    Moby *moby;
    struct Info *info;
    float *axis;

    *(UyaQuadword *)up = 0;
    up[3] = up[2] = 1.f;
    player = vaGetMissionDef_Metropolis(index);
    state = cam->state;
    height = &state->height;
    script = D_00247ED0[cam->id].script;
    state->a = 0;
    state->b = 0;
    script->fov[index] = 90.f;
    anchor = &state->anchor;

    if (player->vehicle) {
        moby = player->vehicle->owner;
        script->target[index] = moby;
        *(UyaQuadword *)anchor->offset = *(UyaQuadword *)D_0039C920[player->vehicle->type];
        *height = D_001DC598[player->vehicle->type];
        anchor->length = vecLength_Metropolis(anchor->offset);
    } else {
        clearQuadword(anchor->offset);
        anchor->length = 0;
        *height = 0;
        moby = player->moby;
    }

    vecScale_Metropolis(matrix[0], moby->matrix[0], -1.f);
    vecScale_Metropolis(matrix[1], moby->matrix[1], -1.f);
    axis = moby->matrix[2];
    *(UyaQuadword *)matrix[2] = *(UyaQuadword *)axis;
    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)moby->pos;
    script->height[index] = moby->pos[2];
    script->delta[index] = 0;
    vecTransformByMatrix4_Metropolis(cam->pos, anchor->offset, matrix);

    clearQuadword(origin);
    info = mobyGetPVarStateObject_Metropolis(moby);
    if (info)
        vecScale_Metropolis(origin, axis, info->height);
    storeLoadedSumXYZ(origin, origin, moby->pos);

    /* Only apply world hits and hits on class 6870. */
    if (vaCollLineFix_Metropolis(origin, cam->pos, 4, 0, 0) &&
            (!D_0025BA00.moby || D_0025BA00.moby->oclass == 6870)) {
        storeLoadedDifferenceXYZ(delta, origin, D_0025BA00.point);
        vecNormalizeToLength_Metropolis(up, delta, 0.02f);
        storeLoadedSumXYZ(cam->pos, D_0025BA00.point, up);
    }

    if (vaCollsphereFix_Metropolis(cam->pos, 0.15f, 4, 0) &&
            (!D_0025BA00.moby || D_0025BA00.moby->oclass == 6870))
        *(UyaQuadword *)cam->pos = *(UyaQuadword *)D_0025BA00.corrected;

    storeLoadedDifferenceXYZ(anchor->offset, cam->pos, moby->pos);
    anchor->length = vecLength3_Metropolis(anchor->offset);

    *(UyaQuadword *)delta = *(UyaQuadword *)moby->pos;
    delta[2] += *height;
    storeLoadedDifferenceXYZ(cam->matrix[0], delta, cam->pos);
    vecNormalizeToLength_Metropolis(cam->matrix[0], cam->matrix[0], 1.f);
    vecCross_Metropolis(cam->matrix[1], cam->matrix[0], up);
    vecNormalizeToLength_Metropolis(cam->matrix[1], cam->matrix[1], 1.f);
    vecCross_Metropolis(cam->matrix[2], cam->matrix[1], cam->matrix[0]);
    script->side[index] = 0;
    script->rate[index] = 0;
}
