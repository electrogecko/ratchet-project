/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef struct {
    u8 pad0[0x60];
    float unk60[16];
    u8 padA0[0xf20];
    float unkFC0[4];
    int unkFD0;
    int unkFD4;
    float unkFD8;
} Player;
void vecTransformByMatrix4_Metropolis(float *, float *, float *);
float vaFastArcTan_Metropolis(float, float);
float springAngleToTarget_Metropolis(float *, int *, void *, float, float, float, float);
void playerApplyEulerDeltaToBodyRotation_Metropolis(Player *, float, float, float);

void playerTurnTransformedTowardIdealThrust_Metropolis(Player *p, void *a1, float f12, float f13, float f14) {
    float v[4];
    float delta;
    float ang;
    vecTransformByMatrix4_Metropolis(v, p->unkFC0, p->unk60);
    ang = vaFastArcTan_Metropolis(v[0], v[1]);
    delta = 0.0f;
    p->unkFD8 = springAngleToTarget_Metropolis(&delta, &p->unkFD4, a1, ang, f12, f13, f14);
    playerApplyEulerDeltaToBodyRotation_Metropolis(p, 0.0f, 0.0f, delta);
}
