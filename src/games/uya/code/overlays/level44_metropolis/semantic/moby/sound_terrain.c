/* Moby frame sounds, terrain placement and bucket counting (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaSoundMobyPlayFunc_Metropolis(int soundId, int flags, Moby *m);
extern void soundStopHandle_Metropolis(int handle);

/* mobyAnimPlaySequenceFrameSounds  46 instructions
 * contract : (Moby *m, int sequence, unsigned short frame) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Plays every frame-triggered sound in a sequence whose trigger point has been
 * reached.
 *
 * ## The sound table follows the frame array
 *
 * Its base is computed as `record + 0x1c + frameCount * 4`, so the records are
 * variable-length and the sounds live immediately past the frames. Each sound entry
 * is 4 bytes: a 16-bit id at +0x00 and a 16-bit trigger point at +0x02.
 *
 * ## The frame is scaled by 16, matching the frame-time unit
 *
 * The caller's frame is shifted left 4 before comparison, which puts it in the same
 * sixteenths `mobyAnimGetScaledFrameTime` produces. So the trigger points are stored
 * in frame-time units, not frame indices, and comparing raw frames would fire
 * everything at once.
 *
 * The loop stops at the first entry whose trigger is still ahead, so the table is
 * required to be sorted ascending. Nothing here enforces that.
 */
void mobyAnimPlaySequenceFrameSounds_Metropolis(Moby *m, int sequence,
                                                unsigned short frame)
{
    unsigned char *cls = (unsigned char *)m->pClass;
    unsigned char *rec;
    unsigned char *sounds;
    int scaled = (int)frame << 4;
    int i;

    if (cls == 0 || sequence >= cls[0x0C]) {
        return;
    }

    rec = *(unsigned char **)(cls + sequence * 4 + 0x48);
    if (rec[0x12] == 0) {
        return;
    }

    sounds = rec + 0x1C + (unsigned int)rec[0x10] * 4;

    for (i = 0; i < rec[0x12]; i++) {
        unsigned char *entry = sounds + i * 4;

        if (scaled < *(unsigned short *)(entry + 0x02)) {
            return;
        }
        vaSoundMobyPlayFunc_Metropolis(*(unsigned short *)entry, 0, m);
    }
}

/* Sound slots, 128 bytes each. +0xdc holds the owning moby and +0xca the sound id
 * the slot is currently playing. */
extern unsigned char g_soundSlots[];   /* 0x1fe1a0 */

#define MOBY_SOUND_WANTED 0x6C   /* the sound this moby wants playing, 0xFF = none */
#define MOBY_SOUND_HANDLE 0x6D   /* the slot currently playing it, 0xFF = none     */

/* mobyAnimSyncLoopedSoundHandle  44 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Reconciles the sound the moby WANTS playing (+0x6c) against the slot actually
 * playing it (+0x6d), starting, stopping or releasing as needed. Called every frame,
 * so it must be idempotent, and it is.
 *
 * ## Handle theft is detected, not prevented
 *
 * When a handle is held, the first check is whether the slot's owner at +0xdc is
 * still this moby. If another moby has taken the slot, this one simply forgets its
 * handle (+0x6d = 0xFF) **without** stopping the sound -- the new owner's sound keeps
 * playing. Stopping it would cut off an unrelated moby's audio.
 *
 * ## A doubleword flag test spanning two named fields
 *
 * The start path tests `m->+0x78` as a **64-bit** load against a mask built by
 * `dsll32` -- bits 47 and 50, which land in bytes +0x7d and +0x7e. horizon names
 * +0x7e `color`, so this doubleword read spans an unnamed region and a named field,
 * exactly like the lights/primaryColor pair at +0x38.
 *
 * The stop path independently tests bit 15 of the halfword at +0x7c, which is bit 7
 * of +0x7d -- the same bit as one of the two in the mask. Two access widths, one
 * flag, which is corroboration rather than contradiction.
 */
void mobyAnimSyncLoopedSoundHandle_Metropolis(Moby *m)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char handle = p[MOBY_SOUND_HANDLE];

    if (handle != 0xFF) {
        unsigned char *slot = g_soundSlots + (unsigned int)handle * 128;

        if (*(Moby **)(slot + 0xDC) != m) {
            p[MOBY_SOUND_HANDLE] = 0xFF;   /* stolen -- forget, do not stop */
            return;
        }

        if (*(short *)(slot + 0xCA) == (short)p[MOBY_SOUND_WANTED]
            && !(m->modeBits & 0x40)
            && !(*(unsigned short *)(p + 0x7C) & 0x8000)) {
            return;
        }

        soundStopHandle_Metropolis(handle);
        p[MOBY_SOUND_HANDLE] = 0xFF;
        return;
    }

    if (p[MOBY_SOUND_WANTED] == 0xFF || (m->modeBits & 0x40)) {
        return;
    }
    if (*(unsigned long long *)(p + 0x78) & (0x9000ULL << 35)) {
        return;
    }
    p[MOBY_SOUND_HANDLE] =
        (unsigned char)vaSoundMobyPlayFunc_Metropolis(p[MOBY_SOUND_WANTED], 4, m);
}

extern int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(
    Moby *m, int instanceGroup);
extern void gfxBuildTerrainInstanceTransform_Metropolis(int index, int flags);
extern unsigned char *g_terrainInstanceTransforms;   /* 0x24906c, stride 0x40 */
extern unsigned char *g_terrainInstanceStates;       /* 0x249064, stride 0x20 */
extern int *g_terrainGroupCount;                     /* 0x2412a0 */
extern unsigned char *g_terrainGroupStates[];        /* 0x2490b8 */

/* mobyTerrainInstancePlaceOnce  44 instructions
 * contract : (Moby *m, int instanceGroup) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : sets modeBits |= 0x41 -- bits 0 and 6 together. Bit 6 is the
 *            "skip anim" flag the update chain reads; bit 0 is the one
 *            attachedMobyTargetIsEligible tests when a moby has no guber object.
 *            So placing a terrain instance both freezes its animation and marks it
 *            untargetable, in one store.
 * note     : the halfword 0x7f80 is written into EVERY group's state record, not
 *            just the placed one -- the loop from group 1 upward mirrors the write
 *            already done for group 0. Skipping the loop when there is only one
 *            group is an optimisation, not a behavioural difference.
 * note     : two parallel arrays with different strides index the same instance --
 *            0x40 for transforms, 0x20 for states. Getting either stride wrong
 *            silently writes into a neighbouring instance.
 */
void mobyTerrainInstancePlaceOnce_Metropolis(Moby *m, int instanceGroup)
{
    int index = terrainInstanceFindNearestFallbackAnyGroup_Metropolis(
        m, instanceGroup);
    unsigned char *transform;
    int group;

    if (index == -1) {
        return;
    }

    m->modeBits |= 0x41;

    transform = g_terrainInstanceTransforms + (unsigned int)index * 0x40;
    *(float *)(transform + 0x30) = m->position[0];
    *(float *)(transform + 0x34) = m->position[1];
    *(float *)(transform + 0x38) = m->position[2];

    *(unsigned short *)(g_terrainInstanceStates
                        + (unsigned int)index * 0x20 + 0x10) = 0x7F80;

    for (group = 1; group < *g_terrainGroupCount; group++) {
        *(unsigned short *)(g_terrainGroupStates[group]
                            + (unsigned int)index * 0x20 + 0x10) = 0x7F80;
    }

    gfxBuildTerrainInstanceTransform_Metropolis(index, 1);
}

extern void *mobyGetPVarStateObject_Metropolis(Moby *m);
extern unsigned short *g_mobyClassBuckets[];   /* 0x28eaa0 */
extern Moby *g_mobyPoolStart;                  /* 0x2485dc */

/* mobyCountActiveInStateOrPVarGate  46 instructions
 * contract : (int bucket, int state, int usePVarGate) -> int
 * confidence: high on the instructions
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : **the name says the opposite of what the code does.** When `state` is
 *            not -1, a moby whose state EQUALS it is skipped, not counted. So this
 *            counts active mobies NOT in the given state. The generated name says
 *            "InState". Reproduced as written; the name comes from the labelling
 *            pass and is not evidence.
 *
 * Walks a bucket's index list counting live mobies, with two optional filters.
 *
 * ## The list is packed 16-bit indices with a terminator bit
 *
 * Each entry is a halfword: bits 0-14 are a moby index, bit 15 terminates the list.
 * The moby address is `poolStart + (index << 8)` -- shifting by 8 rather than
 * multiplying is only correct because `sizeof(Moby)` is 0x100, which is the third
 * independent confirmation of that size.
 *
 * The terminator is tested by shifting the entry left 16 and checking the sign, so
 * the loop runs while bit 15 is clear.
 *
 * Dead mobies are excluded by the same signed-state test the update chain uses --
 * `lb` on +0x20, negative means dead.
 */
int mobyCountActiveInStateOrPVarGate_Metropolis(int bucket, int state, int usePVarGate)
{
    unsigned short *entry;
    int count = 0;

    if (bucket == -1 || bucket == 0xFF) {
        return 0;
    }
    entry = g_mobyClassBuckets[bucket];
    if (entry == 0) {
        return 0;
    }

    for (;;) {
        unsigned short e = *entry;
        Moby *m = (Moby *)((char *)g_mobyPoolStart + ((e & 0x7FFF) << 8));

        if (*(signed char *)((char *)m + 0x20) >= 0) {
            if (state == -1 || *(unsigned char *)((char *)m + 0x20) != state) {
                if (usePVarGate == 0) {
                    count++;
                } else {
                    float *o = (float *)mobyGetPVarStateObject_Metropolis(m);

                    if (o == 0 || 0.0f < *o) {
                        count++;
                    }
                }
            }
        }

        if (e & 0x8000) {
            break;
        }
        entry++;
    }
    return count;
}
