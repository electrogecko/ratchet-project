#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector origin, pos;
    char pad[20];
    unsigned short flags;
    char gap[10];
    u8 frame, next;
    short pad2;
    float blend;
    char more[25];
    u8 alpha, unused, smooth;
    int reserved;
    Vector *frames;
    u8 gap2[3], facing;
    char gap3[68];
    short type;
    char gap4[58];
    Vector prior;
} Moby;

typedef struct {
    int pad[13], time, frame, chunk;
    short length, pad2, count, more, track;
    char gap[22];
    signed char done;
    char gap2[319];
    Moby *objects[16];
} State;

typedef struct {
    char pad[100];
    u8 done;
} Queue;

extern Queue D_0025B7C0;
extern State D_00259180;
extern float D_00248050;
extern int D_002405E8, D_001A5990[];
extern short D_002257E4[];
extern int *D_002412E4;

extern void levelStreamQueueFlushAndInit_Metropolis(Queue *);
extern void vaModePopStackedChange_Metropolis(int, int);
extern void frameClearTransientRenderState_Metropolis(void);
extern void levelStreamFadeResetRuntimeDrawState_Metropolis(void);
extern void mobyDispatchBuiltActiveUpdateChain_Metropolis(void);
extern void soundUpdateAmbientEmitterRecords_Metropolis(void);
extern void vaUpdateParts_Metropolis(void);
extern float dampFloatTowardTarget_Metropolis(float *, float, float);
extern void trackPromoteQueuedTransitionSlot_Metropolis(void);
extern int levelStreamQueueDispatchNext_Metropolis(Queue *);
extern void assetPumpTransfersUntilIdle_Metropolis(int);
extern void levelStreamFadeSpawnPreviewMobys_Metropolis(void);
extern void levelStreamFadePrefetchPreviewChunk_Metropolis(int);
extern int modeUpdateLevelStreamCameraSample_Metropolis(void);
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *);
extern void vecScale_Metropolis(float *, float *, float);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);
extern float vecDistance_Metropolis(float *, float *);
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern void mobyRefreshEffectFacingVector_Metropolis(Moby *);
extern void levelStreamFadeApplyMobyVisualTreatments_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void UpdatePointLights_Metropolis(void);
extern void mobyUpdatePlayerPathDirectionGlobals_Metropolis(void);
extern void frameUpdateGameplayCounters_Metropolis(void);

void modeUpdateLevelStreamFade_Metropolis(void)
{
    int skip, end;

    if (D_00259180.done)
        return;
    if (!D_00259180.length) {
        levelStreamQueueFlushAndInit_Metropolis(&D_0025B7C0);
        D_00259180.done = 1;
        vaModePopStackedChange_Metropolis(0, 0);
        return;
    }

    if (D_00259180.time + 15 > D_00259180.length) {
        int cutoff = D_00259180.length - 15;

        /* Keep the start of the fade separate from the elapsed frame count. */
        __asm__("" : "+r"(cutoff));
        D_00248050 = (D_00259180.time - cutoff) * (1.f / 15.f);
    }

    frameClearTransientRenderState_Metropolis();
    levelStreamFadeResetRuntimeDrawState_Metropolis();
    mobyDispatchBuiltActiveUpdateChain_Metropolis();
    soundUpdateAmbientEmitterRecords_Metropolis();
    vaUpdateParts_Metropolis();

    D_00259180.frame++;
    D_00259180.time++;
    if (D_00259180.time < 30) {
        dampFloatTowardTarget_Metropolis(&D_00248050, 0.f, .040000003f);
        if (D_00248050 > 1.f)
            D_00248050 = 1.f;
    }
    if (D_00259180.time >= D_00259180.track)
        trackPromoteQueuedTransitionSlot_Metropolis();

    skip = 0;
    end = D_00259180.time >= D_00259180.length;
    if (D_00259180.time >= 18 && D_00248050 == 0.f &&
        !(D_002405E8 & 128) && (D_002405E8 & ~192) != 2) {
        if (!(D_002405E8 & ~192) && (D_002412E4[105] & 0x9ff))
            skip = 1;
        else if (D_002412E4[105] & 0x800)
            skip = 1;
    }

    if (skip) {
        D_002405E8 &= ~128;
        D_0025B7C0.done = 1;
        levelStreamQueueFlushAndInit_Metropolis(&D_0025B7C0);
        D_00259180.done = 1;
        vaModePopStackedChange_Metropolis(0, 0);
    } else if (end) {
        D_002405E8 &= ~128;
        D_00259180.done = 1;
        if (!levelStreamQueueDispatchNext_Metropolis(&D_0025B7C0))
            vaModePopStackedChange_Metropolis(0, 0);
    } else {
        int sample, i;
        int limit = D_001A5990[0] ? 80 : 96;

        if (D_00259180.frame >= limit) {
            D_00259180.chunk++;
            if (D_002257E4[0])
                assetPumpTransfersUntilIdle_Metropolis(1);
            levelStreamFadeSpawnPreviewMobys_Metropolis();
            levelStreamFadePrefetchPreviewChunk_Metropolis(D_00259180.chunk + 1);
        }

        sample = modeUpdateLevelStreamCameraSample_Metropolis();
        for (i = 0; i < D_00259180.count; i++) {
            Vector first, second;
            Moby *m = D_00259180.objects[i];
            Vector *frames;
            int frame = D_00259180.frame >> 1;

            m->next = frame + 1;
            m->frame = frame;
            mobyAnimRefreshFramePointers_Metropolis(m);
            m->blend = (D_00259180.frame & 1) * .5f;
            if (sample && (D_00259180.frame & 1) && !m->type)
                m->blend = 1.f;

            frames = m->frames;
            vecScale_Metropolis(first, frames[m->frame], 1.f - m->blend);
            vecScale_Metropolis(second, frames[m->next], m->blend);
            /* Preserve the first sample in vf2 through the XYZ sum. */
            {
                register UyaQuadword sum __asm__("vf2") = loadVector(first);
                __asm__("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(loadVector(second)));
                __asm__("sqc2 %1,%0" : "=m"(*(UyaQuadword *)m->pos) : "j"(sum) : "memory");
            }
            m->alpha = 255;
            mobyRefreshTransformBoundsAndGrid_Metropolis(m);

            if (m->smooth) {
                if (D_00259180.chunk && D_00259180.frame < 16) {
                    float dist = vecDistance_Metropolis(m->origin, m->prior);
                    if (dist < 20.f) {
                        float t = D_00259180.frame * (1.f / 16.f);
                        vecLerp3_Metropolis(m->origin, m->prior, m->origin, t);
                        m->origin[3] += dist * (1.f - t);
                    }
                } else {
                    *(UyaQuadword *)m->prior = *(UyaQuadword *)m->origin;
                    m->flags |= 256;
                }
            }
            if (m->facing)
                mobyRefreshEffectFacingVector_Metropolis(m);
        }
    }

    levelStreamFadeApplyMobyVisualTreatments_Metropolis();
    soundUpdateListenerAndBackend_Metropolis();
    UpdatePointLights_Metropolis();
    mobyUpdatePlayerPathDirectionGlobals_Metropolis();
    frameUpdateGameplayCounters_Metropolis();
}
