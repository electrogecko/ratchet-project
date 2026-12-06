/* Team-damage objective debris emission and main lifecycle update.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern float D_247B54;
extern int D_247B58;
extern int D_247B5C;
extern float D_247B60;
extern float D_247B64;
extern float D_247B68;
extern float D_247B6C;
extern int D_247B70;
extern int D_247B74;
extern float D_247B78;
extern float D_247B7C;
extern int D_247B80;
extern float D_247B84;
extern float D_247B88;
extern int D_247B90;
extern float D_247B94;
extern int D_247B98;
extern int D_247B9C;
extern unsigned char *D_29315C;
extern unsigned char *D_2417C0;
extern Moby *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned char D_1FE1A0[];

extern void randomScatterVectorWide_Metropolis(
    float minimumRadius, float maximumRadius, float *out);
extern void weaponImpactBurstEmitDebrisSpray_Metropolis(
    float f12Value, float f13Value, float f14Value,
    const float *position, const float *defaultVector,
    int i06, int i07, int i08, int i09, int i10, int i11);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int minimum, int maximum);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void *vaPartType7fSpawnColorMoveFall_Metropolis(
    const float *position, const float *velocity, short lifetime,
    unsigned char flag, unsigned int colorA, unsigned int colorB,
    int textureIndex, float heightStart, float heightEnd, float scale);
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05, int i06, int i07,
    int i08, int i09, int i10, int i11, int i12, int i13, int i14,
    int i15, int i16, int i17, int i18, int i19, int i20, int i21,
    int i22, int i23, int i24, int i25);

extern void mobyUpdateColorPulse_Metropolis(Moby *moby, void *pulse);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern int oClass0cbeGetSlotTeamValue_Metropolis(Moby *moby);
extern void *guberMobyEnsureStatic_Metropolis(Moby *moby);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *moby, int slot);
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, Moby *moby);
extern void teamDamageObjectiveApplyLocalDamageFeedback_Metropolis(Moby *moby);
extern int mobyConsumeStateEntryLatch_Metropolis(Moby *moby);
extern void teamDamageObjectiveSpawnDestroyedBurst_Metropolis(Moby *moby);
extern void soundStopHandlesForOwner_Metropolis(Moby *moby, int mode);
extern void teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(
    float f12Value, float f13Value, float f14Value, float f15Value,
    Moby *moby, int i05, int i06, int i07);

#define TU32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define TU16(base, offset) (*(short *)((unsigned char *)(base) + (offset)))
#define TUF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))
#define TUP(base, offset)  (*(void **)((unsigned char *)(base) + (offset)))
#define TUU8(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))

static void teamDamageObjectiveFinishDebrisParticle(void *particlePointer)
{
    unsigned char *particle = (unsigned char *)particlePointer;

    if (particle != 0) {
        particle[9] = 0xF2;
        particle[3] = randomIntMod_Metropolis(D_247B80) == 0
            ? 0x48 : 0x44;
        particle[2] = D_29315C[3];
    }
}

/* teamDamageObjectiveEmitDebrisParticleSet_Metropolis  229 instructions
 * contract : emit one base spray, an optional shared burst, and N paired debris attempts
 * confidence: high
 * matchable: NO -- one spray has eleven ABI lanes and the optional burst has thirty
 * risks    : nonpositive/random moduli and texture-table pointer retain retail trust
 *
 * The initial scatter uses [global/120, global/60], then the impact spray restores
 * f12=-100000, f13=scale*global, f14=-5 and all eight integer lanes. A positive
 * chance divisor triggers the 30-argument burst only when randomIntMod returns zero.
 * Each positive-count iteration always attempts one type-7f particle; three quarters
 * also scale/abs the vector and attempt a second. Spawned particles receive byte nine
 * 0xf2, render 0x48 only on random zero (else 0x44), and texture byte D_29315C[3].
 */
void teamDamageObjectiveEmitDebrisParticleSet_Metropolis(
    float burstScale, const float *position, int particleCount,
    int debrisSprayArgument, int burstChanceDivisor)
{
    float velocity[4];

    randomScatterVectorWide_Metropolis(
        (D_247B54 * 0.5f) * 0.016666668f,
        D_247B54 * 0.016666668f, velocity);
    weaponImpactBurstEmitDebrisSpray_Metropolis(
        -100000.0f, burstScale * D_247B60, -5.0f,
        position, velocity, D_247B5C, 7, 5, D_247B58,
        debrisSprayArgument, 0);

    if (burstChanceDivisor > 0 &&
        randomIntMod_Metropolis(burstChanceDivisor) == 0) {
        sharedEffectBurstCreate_Metropolis(
            burstScale * 0.6f, 0.0f, 0.0f, 0.0f, position,
            0, 2, 2, 2, 1, 2, 1,
            0, 1, 0, 0, 0, 0, 0x01010000, 0,
            0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
            0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
            0x003064FF, 0);
    }

    while (particleCount > 0) {
        int spin;
        float height;
        float randomScale;
        void *particle;

        randomScatterVectorWide_Metropolis(
            (D_247B64 * 0.5f) * 0.016666668f,
            D_247B64 * 0.016666668f, velocity);
        spin = randomIntRangeInclusive_Metropolis(-2, 2);
        height = (D_247B6C * burstScale) * 210000.0f;
        randomScale = randomFloatRange_Metropolis(
            D_247B78 * 0.6f, D_247B78);
        particle = vaPartType7fSpawnColorMoveFall_Metropolis(
            position, velocity, (short)D_247B70, (unsigned char)spin,
            0x7F407FFFu, 0x00407FFFu, 0,
            height, height, randomScale);
        teamDamageObjectiveFinishDebrisParticle(particle);

        if (randomIntMod_Metropolis(4) != 0) {
            float heightStart;
            float heightEnd;

            vecScale_Metropolis(D_247B68, velocity, velocity);
            velocity[2] = __builtin_fabsf(velocity[2]);
            spin = randomIntRangeInclusive_Metropolis(-2, 2);
            heightStart =
                ((D_247B6C * burstScale) * 0.3f) * 210000.0f;
            heightEnd =
                ((D_247B6C * burstScale) * 0.04f) * 210000.0f;
            randomScale = randomFloatRange_Metropolis(
                D_247B7C * 0.6f, D_247B7C);
            particle = vaPartType7fSpawnColorMoveFall_Metropolis(
                position, velocity, (short)D_247B74, (unsigned char)spin,
                0x7F0048FFu, 0x000048FFu, 0,
                heightStart, heightEnd, randomScale);
            teamDamageObjectiveFinishDebrisParticle(particle);
        }
        --particleCount;
    }
}

/* teamDamageObjectiveUpdate_Metropolis  173 instructions
 * contract : initialize team ownership, maintain active feedback, and drive destruction debris
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : linked-control index, guber vtable, sound-table handle, and class scale
 *            are trusted; state-timer and debris counters retain wrapping arithmetic
 *
 * The unsigned state timer increments except at 0xffff. Non-destroyed states update
 * the color pulse. State zero deletes when config +0x190 is clear; otherwise it resolves
 * optional linked team, stores that team in static guber +0x28 and pvar +0x88, registers
 * the moby, derives mutually exclusive trigger bits through two vtable probes, and seeds
 * health/sound/state fields. State one validates the 0x80-stride sound record before replay
 * and applies local feedback. State two runs entry destruction once, but consumes random(4)
 * every frame; a zero with positive debris count emits one scaled set and decrements it.
 */
void teamDamageObjectiveUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned short stateTimer = *(unsigned short *)((unsigned char *)moby + 0x96);
    unsigned char state;

    if (stateTimer != 0xFFFFu) {
        *(unsigned short *)((unsigned char *)moby + 0x96) =
            (unsigned short)(stateTimer + 1u);
    }
    if ((unsigned char)moby->state != 2)
        mobyUpdateColorPulse_Metropolis(moby, pvars + 0x70);
    state = (unsigned char)moby->state;

    if (state == 0) {
        int team = -1;

        if (TUU8(D_2417C0, 0x190) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        if (TU32(pvars, 0x8C) >= 0) {
            Moby *linked =
                (Moby *)((unsigned char *)vaBEGIN_MOBY_PTR_Metropolis +
                         TU32(pvars, 0x8C) * 0x100);

            team = oClass0cbeGetSlotTeamValue_Metropolis(linked);
        }
        {
            unsigned char *staticGuber =
                (unsigned char *)guberMobyEnsureStatic_Metropolis(moby);
            unsigned char *object;
            unsigned char *vtable;
            int (*probe)(void *, int);
            unsigned char triggers;

            TU32(staticGuber, 0x28) = team;
            TU32(pvars, 0x88) = team;
            mobyRegisterTrackedMoby_Metropolis(moby, -1);
            object = (unsigned char *)vaGuberGetObjectByMoby_Metropolis(moby);
            vtable = (unsigned char *)TUP(object, 0x14);
            probe = *(int (**)(void *, int))(vtable + 0x1C);
            triggers = TUU8(moby, 0xBE);
            if (probe(object, 0) != 0) {
                triggers = (unsigned char)((triggers | 0x10u) & 0xF7u);
            } else if (probe(object, 1) != 0) {
                triggers = (unsigned char)((triggers | 0x08u) & 0xEFu);
            } else {
                triggers &= 0xE7u;
            }
            TUU8(moby, 0xBE) = triggers;
        }

        TU32(pvars, 0x90) = 0;
        moby->modeBits |= 0x4000u;
        TU32(pvars, 0x94) = -1;
        TUU8(pvars, 0x3E) = 3;
        TUU8(pvars, 0x38) = (unsigned char)team;
        TUF(pvars, 0x30) = (float)TU16(pvars, 0x34);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    } else if (state == 1) {
        int handle = TU32(pvars, 0x94);
        int invalid = handle == -1;

        if (!invalid) {
            unsigned char *record = D_1FE1A0 + handle * 0x80;

            invalid = TUP(record, 0xDC) != moby || TUU8(record, 0xD0) == 0;
        }
        if (invalid)
            TU32(pvars, 0x94) = vaSoundMobyPlayFunc_Metropolis(1, 4, moby);
        teamDamageObjectiveApplyLocalDamageFeedback_Metropolis(moby);
    } else if (state == 2) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            teamDamageObjectiveSpawnDestroyedBurst_Metropolis(moby);
            TUP(moby, 0x98) = 0;
            moby->modeBits =
                (unsigned short)((moby->modeBits | 0x41u) & 0xEFFFu);
            soundStopHandlesForOwner_Metropolis(moby, 1);
            TU32(pvars, 0x84) = D_247B9C;
        }

        if (randomIntMod_Metropolis(4) == 0 && TU32(pvars, 0x84) > 0) {
            float scale = moby->scale /
                TUF(moby->pClass, 0x24);

            teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(
                D_247B94 * scale, D_247B84 * scale,
                D_247B88 * scale, scale,
                moby, D_247B90, 50, D_247B98);
            TU32(pvars, 0x84) = (int)((unsigned int)TU32(pvars, 0x84) - 1u);
        }
    }
}
