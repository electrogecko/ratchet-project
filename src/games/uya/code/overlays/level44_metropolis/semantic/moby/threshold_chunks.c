/* Moby damage-threshold chunk spawning (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern void mobyAnimGetBlendShapeRange_Metropolis(Moby *m, int *outCount, int *outShift);
extern float randomSignedFloatRange_Metropolis(float lo, float hi);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float vaFastCosf_Metropolis(float a);
extern float vaFastSinf_Metropolis(float a);
extern void *chunkSpawn_Metropolis(Moby *m, int a1, int oClass, int index,
                                   float *position, float *rotation, float *velocity,
                                   int t3, float f12, float f13,
                                   int stack0, int stack8, int stack10);
extern void soundPlayGlobalDefinition_Metropolis(int id, int a, int b);
extern void chunkMobyUpdate_Metropolis(void);

extern unsigned char g_mobyChunkContext[];   /* 0x249e80, heading at +0x158 */
extern float g_mobyChunkSpawnParam;          /* %gp_rel 0x1d7bc0 */

#define MOBY_THRESHOLD_BITS 0x7C   /* 16-bit set, one bit per threshold slot */
#define DEG_TO_RAD          0.0174533f   /* 0x3C8EFA35 */
#define PER_FRAME           (1.0f / 60.0f)

/* mobyUpdateTimedThresholdBits  198 instructions
 * contract : (Moby *m, unsigned char *thresholds, void *state) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : chunkSpawn takes thirteen arguments across registers and stack; the
 *            arity is read from the call setup rather than from a definition.
 *            Several of its constants (0xB4, 0x80, 15.0) are reproduced bare.
 *
 * Arms and fires per-slot thresholds as a value falls, spawning debris and playing
 * a sound the first time anything fires.
 *
 * ## Arming and firing are separate passes with opposite comparisons
 *
 * The arming pass runs only when `thresholds[+0x10]` is zero and the state value is
 * non-zero. It sets a bit when the scaled value is **above** that slot's threshold
 * -- so a slot is armed while the value is still healthy.
 *
 * The firing pass runs when the state value is **below** `thresholds[+0x10]`. It
 * clears a bit when the scaled value has dropped **below** the threshold, spawns a
 * chunk, and moves on.
 *
 * Two passes, two directions, and a bit must be armed in one before it can fire in
 * the other. Collapsing them into a single comparison would make thresholds fire
 * immediately on the frame they are crossed downward without ever having been
 * armed -- which for a moby that spawns below its threshold means firing every
 * slot at once.
 *
 * Both scale the value identically: `value / count * 255`, truncated to a byte. So
 * thresholds are stored as 0..255 fractions rather than absolute values.
 *
 * ## The sound plays once per call, not once per chunk
 *
 * A latch is set after the first spawn and suppresses the sound for every later
 * slot in the same call. Fifteen slots firing together produce one sound.
 *
 * ## The velocity is built in polar form
 *
 * A random 90..120 **degrees** is converted with pi/180, added to a global heading,
 * and turned into a horizontal cos/sin pair scaled by a random 2..4 speed. The
 * vertical component is a separate random 5..8. All three are divided by 60, so the
 * randoms are per-second and the stored velocity is per-frame -- the same 1/60
 * convention mobyLoadSequenceDamagePulseConfig uses.
 */
void mobyUpdateTimedThresholdBits_Metropolis(Moby *m, unsigned char *thresholds,
                                             void *state)
{
    unsigned char *st = (unsigned char *)state;
    unsigned char *p = (unsigned char *)m;
    float value = *(float *)st;
    int soundPlayed = 0;
    int i;

    if (*(float *)(thresholds + 0x10) == 0.0f && value != 0.0f) {
        int count, shift;
        int mask;
        unsigned int scaled;
        float v = (value < 0.0f) ? 0.0f : value;

        mobyAnimGetBlendShapeRange_Metropolis(m, &count, &shift);
        mask = count;
        scaled = (unsigned int)(v / (float)*(short *)(st + 0x04) * 255.0f) & 0xFF;

        for (i = 0; i < 15; i++) {
            if ((mask & (1 << i)) != 0
                && thresholds[i] != 0
                && thresholds[i] < scaled) {
                *(unsigned short *)(p + MOBY_THRESHOLD_BITS) |= (1 << i);
            }
        }
    }

    if (!(value < *(float *)(thresholds + 0x10))) {
        return;
    }

    {
        float v = (value < 0.0f) ? 0.0f : value;
        unsigned int scaled =
            (unsigned int)(v / (float)*(short *)(st + 0x04) * 255.0f) & 0xFF;

        for (i = 0; i < 15; i++) {
            unsigned short bit = (unsigned short)(1 << i);
            float velocity[4];
            float heading, speed;
            void *chunk;

            if (!(*(unsigned short *)(p + MOBY_THRESHOLD_BITS) & bit)) {
                continue;
            }
            if (!(scaled < thresholds[i])) {
                continue;
            }

            heading = angleAddWrapPi_Metropolis(
                randomSignedFloatRange_Metropolis(90.0f, 120.0f) * DEG_TO_RAD,
                *(float *)(g_mobyChunkContext + 0x158));

            speed = randomFloatRange_Metropolis(2.0f, 4.0f) * PER_FRAME;
            velocity[0] = vaFastCosf_Metropolis(heading) * speed;
            velocity[1] = vaFastSinf_Metropolis(heading) * speed;
            velocity[2] = randomFloatRange_Metropolis(5.0f, 8.0f) * PER_FRAME;
            velocity[3] = 0.0f;

            chunk = chunkSpawn_Metropolis(m, 1, m->oClass, i,
                                          m->position, m->rotation, velocity,
                                          0xFF, g_mobyChunkSpawnParam, 15.0f,
                                          0xB4, 0, 0x80);
            if (chunk != 0) {
                *(void **)((char *)chunk + 0x64) =
                    (void *)chunkMobyUpdate_Metropolis;
            }

            *(unsigned short *)(p + MOBY_THRESHOLD_BITS) &= (unsigned short)~bit;

            if (!soundPlayed) {
                soundPlayGlobalDefinition_Metropolis(7, 0, 0);
            }
            soundPlayed = 1;
        }
    }
}
