/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    char pad[16];
    int unk10;
    char pad2[44];
} TrailNode;

typedef struct {
    char pad[52];
    int idxA;
    int idxB;
    char pad2[32];
    TrailNode *nodes;
} LavaPv;

typedef struct {
    char pad[104];
    LavaPv *pVar;
} LavaMoby;

int func_0019D650(void);
void lavaGunEmitTrailSegmentParticleA_Metropolis(LavaMoby *, TrailNode *);
void vaPartType19SpawnCollisionColorFade_Metropolis(TrailNode *, int *, int, float, float);

void lavaGunEmitCurrentTrailParticles_Metropolis(LavaMoby *m) {
    LavaPv *pv = m->pVar;
    int b = pv->idxB + 2;
    int idx = b - pv->idxA;
    if (idx < 0) {
        idx += 35;
    }
    if (func_0019D650() % 7 == 0) {
        lavaGunEmitTrailSegmentParticleA_Metropolis(m, &pv->nodes[idx]);
    }
    if (func_0019D650() % 22 == 0) {
        vaPartType19SpawnCollisionColorFade_Metropolis(&pv->nodes[idx], &pv->nodes[idx].unk10, 0, -1.0f, 0.0f);
    }
}
