/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad[192];
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
} CamSub;

typedef struct {
    char pad[240];
    CamSub *p240;
} Cam336;

typedef struct {
    char pad[336];
    Cam336 c150;
    char pad2[784 - 336 - sizeof(Cam336)];
    char unk310[32];
    u128 unk330;
    u128 unk340;
    u128 unk350;
    char unk360[16];
    u128 unk370;
    char pad3[1120 - 0x380];
} CamCtx;

extern CamCtx D_0024A040[];
void vecNormalizeToLength_Metropolis(Vec4 *, Vec4 *, float);
void cameraSolveTransitionAngles_Metropolis(void *, void *, void *, Vec4 *, Vec4 *, Vec4 *);

void cameraSeedTransitionFromActiveCamera_Metropolis(int idx) {
    Vec4 v0, v1, v2;
    CamCtx *c = &D_0024A040[idx];
    Cam336 *sub = &c->c150;
    vecNormalizeToLength_Metropolis(&v0, &sub->p240->v0, 1.0f);
    vecNormalizeToLength_Metropolis(&v1, &sub->p240->v1, 1.0f);
    vecNormalizeToLength_Metropolis(&v2, &sub->p240->v2, 1.0f);
    c->unk330 = *(u128 *)&v0;
    c->unk340 = *(u128 *)&v2;
    cameraSolveTransitionAngles_Metropolis(c->unk310, c->unk360, (char *)c + 400, &v0, &v1, &v2);
    c->unk350 = c->unk370;
}
