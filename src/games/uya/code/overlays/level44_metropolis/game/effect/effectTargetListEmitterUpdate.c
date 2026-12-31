// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001DC434

typedef unsigned char u8;
typedef struct {
    u8 *targets[15];
    short count;
    short time;
    float size;
    float height;
    u8 kind, mode, timer, flags;
} Emitter;

extern unsigned short D_001DC434;
extern float D_00242AB0[4];
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern void effectMotionPVarOffsetToWorld_Metropolis(u8 *, float *);
extern void weaponImpactBurstEmitDebrisSpray_Metropolis(float *, float *, int, int, int, int, int, int, float, float, float);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);

void effectTargetListEmitterUpdate_Metropolis(u8 *obj)
{
    Emitter *p = *(Emitter **)(obj + 104);
    float point[4] __attribute__((aligned(16)));
    int i;
    int skipped;

    switch (obj[32]) {
    case 0:
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        p->time = D_001DC434;
        if (p->height == -100000.0f)
            p->height = collSampleRaisedPointLineHit_Metropolis((float *)(obj + 16), 0, 0, 0.5f) + 0.1f;
        break;

    case 1:
        skipped = 0;
        for (i = 0; p && i < p->count; i++) {
            u8 *target = p->targets[i];

            if (!target || target[32] == 254 || target[32] == 253 ||
                (*(unsigned short *)(target + 52) & 2) || !*(void **)(target + 104)) {
                skipped++;
                continue;
            }
            effectMotionPVarOffsetToWorld_Metropolis(target, point);
            weaponImpactBurstEmitDebrisSpray_Metropolis(
                point, D_00242AB0, 30, 7, 6, 2, 64, 2, p->height, p->size, -11.0f);
        }

        if ((!p->timer && (skipped == p->count || vaFastDecTimeShort_Metropolis(&p->time))) ||
            (p->timer && p->flags))
            vaMobyDeleteFunc_Metropolis(obj);
        break;
    }
}
