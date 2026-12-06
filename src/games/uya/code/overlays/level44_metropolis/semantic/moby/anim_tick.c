/* Moby animation tick (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaSoundMobyPlayFunc_Metropolis(int soundId, int arg1, Moby *m);
extern void mobyAnimSyncLoopedSoundHandle_Metropolis(Moby *m);

extern int g_mobyAnimSoundStagger;   /* 0x1d5a1c, %gp_rel -0x6e94 */

/* The Moby's animation block, 0x40..0x5c. It is the same 0x1c bytes the animation
 * layer carries at 0x20..0x3c, field for field:
 *
 *   +0x40 b  previous frame     +0x41 b  current frame
 *   +0x42 b  previous sequence  +0x43 b  current sequence
 *   +0x44 f  progress           +0x48 f  weight        +0x4c f  rate
 *   +0x58 w  previous frame's pose buffer
 *   +0x5c w  current frame's pose buffer
 *
 * The class pointer is NOT at a fixed offset from the block -- a Moby keeps it at
 * +0x24 and a layer at +0x14 -- so the correspondence is the block, not the struct.
 * Both index the same sequence table at `class + 0x48 + sequence * 4`.
 */
#define ANIM_PREV_FRAME 0x40
#define ANIM_FRAME      0x41
#define ANIM_PREV_SEQ   0x42
#define ANIM_SEQ        0x43
#define ANIM_PROGRESS   0x44
#define ANIM_WEIGHT     0x48
#define ANIM_RATE       0x4C
#define ANIM_PREV_POSE  0x58
#define ANIM_POSE       0x5C

#define ANIM_RESULT     0x60   /* flags written on every exit */
#define TICK_ADVANCED   0x01
#define TICK_WRAPPED    0x02

#define ANIM_SOUND_A    0x6C   /* 0xFF = none */
#define ANIM_SOUND_B    0x6D   /* 0xFF = none */
#define ANIM_EVENTS     0x6E   /* pending frame-event count */

#define SEQ_TABLE       0x48
#define SEQ_FRAMECOUNT  0x10
#define SEQ_EVENTCOUNT  0x12
#define SEQ_FIXED_RATE  0x18   /* word; 0 = take the rate from the frame instead */
#define SEQ_FRAMES      0x1C

/* Frame events sit past the frame pointer array, four bytes each. */
#define EVENT_SOUND     0x00
#define EVENT_AT        0x02   /* trigger position, sixteenths of a frame */

/* mobyAnimTickMain  196 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 *            subtract in the function is the trapping form, the step uses the FPU
 *            accumulator (`adda.s` + `madd.s`), and the progress range tests are
 *            done by `dsub` on the raw float bits. GCC emits none of these.
 * matchable : no -- hand-written. Every integer add, subtract and doubleword
 *            subtract in the function is the trapping form, the step uses the FPU
 *            accumulator (`adda.s` + `madd.s`), and the progress range tests are
 *            done by `dsub` on the raw float bits. GCC emits none of these.
 * risks    : the split between the two sequence-record bytes at +0x12 and +0x13 is
 *            read from two different consumers and is not fully pinned; see below.
 *
 * Advances one moby's animation by `weight * rate`, crossing frame boundaries in
 * either direction, then fires whatever sounds the crossing passed over.
 *
 * ## The step depends on whether a blend is in flight
 *
 * `+0x42 == +0x43` -- previous sequence equals current -- is ordinary playback, and
 * the step is `progress + weight * rate`, computed through the FPU accumulator so it
 * is a single rounding. When they differ a blend is running and the step is
 * `progress + rate`, with the weight left out entirely. So a moby playing at half
 * speed still blends at full speed, which is almost certainly deliberate: the blend
 * is a fixed-duration transition, not part of the animation.
 *
 * ## The snap band is an integer comparison on float bits
 *
 * Rather than two `c.lt.s`, the tick subtracts the raw bits: progress is forced to
 * exactly 1.0 when its bit pattern falls in [0x3f7f0000, 0x3f808000], i.e.
 * [0.99609375, 1.00390625]. Two `dsub`s ORed together, tested with one `bgtz` --
 * negative in either makes the OR negative. It works only because the interval lies
 * entirely in the positives, where float bit order matches integer order. The layer
 * advance does the same job in floating point with a wider band, (0.99, 1.01); the
 * two are not interchangeable at the edges.
 *
 * ## Both loops re-time the leftover through the old rate and the new one
 *
 * Forward: `p = ((p - 1) / oldRate) * newRate`. Backward: `p = (p / oldRate) *
 * newRate + 1`. The asymmetry is right -- going backward `p` is already negative, so
 * the `+ 1` after rescaling is what lands it back in [0, 1).
 *
 * ## Where the new rate comes from
 *
 * `seqRec->+0x18` is a fixed rate for the whole sequence. When it is zero the rate
 * is instead the float at offset 0 of a frame's **pose buffer**, which is exactly
 * the `1.0f / frameTicks` field `mobyAnimDecodeFramePoseBuffer` writes there. Two
 * independently-read functions agreeing on that field is what pins it; see
 * `decomp_notes/moby_pose_buffer_format.md`.
 *
 * Which frame's buffer differs by direction, and both are the same rule: the rate
 * belongs to the interval, and the interval is named by its **starting** frame.
 * Going forward that is the frame being left, so the buffer read is the old `+0x5c`
 * before it is overwritten. Going backward it is the frame being entered, so the
 * buffer read is the newly loaded one. The layer advance follows the same rule.
 *
 * ## The backward loop shifts the pose pair the other way
 *
 * Forward moves `+0x5c` into `+0x58` and loads a new `+0x5c`. Backward moves `+0x58`
 * into `+0x5c` and loads a new `+0x58`. Getting that wrong produces an animation
 * that plays backwards while interpolating forwards, which looks like a physics bug
 * rather than an indexing one.
 *
 * ## The forward loop loads the next frame pointer before bounds-checking it
 *
 * `seqRec->frames[frame + 1]` is read, then discarded and re-read at index 0 when
 * the frame count says the sequence wrapped. So one word past the frame array is
 * touched on every wrapping tick. It is in bounds of the sequence record -- the
 * event table starts exactly there -- so this is a note, not a hazard. Reordering it
 * to check first would be the obvious "tidy-up" and would change the instruction
 * stream for nothing.
 *
 * ## Frame events are matched against the interval, in sixteenths of a frame
 *
 * Position is `frame * 16 + trunc(progress * 16)`, and an event fires when its
 * trigger lands in `(oldPosition, newPosition]`. The search is a linear walk bounded
 * by the event count, and it fires **at most one** event per tick, tail-calling
 * `vaSoundMobyPlayFunc` rather than continuing.
 *
 * Two consequences worth stating because neither is visible from the call site:
 *
 *   - `blez` on `newPosition - oldPosition` means a tick that **wrapped** the
 *     sequence skips events entirely, because the new position is numerically
 *     smaller. Events near the end of a looping sequence are dropped on the loop
 *     tick.
 *   - a tick that crosses several triggers fires only the first.
 *
 * Neither is a hazard -- nothing is read out of bounds -- but a reconstruction that
 * "fixed" either would stop matching the game's audio.
 *
 * ## The event table and the decode table share a base
 *
 * Events are 4-byte records starting at `seqRec + 0x1c + frameCount * 4`, the same
 * address `mobyAnimLayerAdvanceAndBuildPose` offsets by `seqRec[0x13] * 4` to reach
 * the decoder's table. The natural reading is that `seqRec[0x13]` counts the event
 * records so the decode table follows them, which would make `+0x12` and `+0x13` the
 * same number seen by two consumers. They are distinct bytes and this function only
 * reads `+0x12`, so the relationship is stated as a risk rather than a finding.
 *
 * ## Resolving a blend edits a register, not the moby
 *
 * When the blend resolves, the local copy of the sound word is rebuilt as
 * `(eventCount << 16) | 0xffff`. Only `+0x6e` is written back; `+0x6c` and `+0x6d`
 * keep their sound ids in memory. The effect is that the looped-sound sync is
 * skipped for exactly the tick a blend completes on, and resumes the next one.
 *
 * ## The looped-sound callback is staggered across four frames
 *
 * When `+0x6d` is 0xFF the sync call is gated on `(mobyIndex & 3) == (global & 3)`,
 * with the index recovered as `(char *)m >> 8` -- the same `sizeof(Moby) == 0x100`
 * shift `mobyInitFromOClass` uses in reverse. So a quarter of mobys get their looped
 * sound resynced per frame. When `+0x6d` is a real sound id the gate is skipped and
 * the sync happens every frame.
 *
 * The three bytes at +0x6c..+0x6e are loaded as one word and the top byte masked
 * off, so "no sounds and no events" is a single comparison against 0xffff. That is
 * also exactly what `mobyInitFromOClass` seeds them to.
 */
void mobyAnimTickMain_Metropolis(Moby *m)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *cls = (unsigned char *)m->pClass;
    unsigned char *seqRec = 0;

    /* +0x48 and +0x4c arrive as one `ld` -- the eighth doubleword-coalesced field
     * pair in this cluster. Both halves are tested as integers before either is
     * used as a float. */
    unsigned int weightBits = *(unsigned int *)(p + ANIM_WEIGHT);
    unsigned int rateBits = *(unsigned int *)(p + ANIM_RATE);
    float weight = *(float *)(p + ANIM_WEIGHT);
    float rate = *(float *)(p + ANIM_RATE);

    unsigned int soundWord = *(unsigned int *)(p + ANIM_SOUND_A) & 0x00FFFFFF;
    unsigned char prevSeq = p[ANIM_PREV_SEQ];

    /* The event window's low end, captured before anything moves. */
    int windowFrame = p[ANIM_PREV_FRAME];
    float windowProgress = *(float *)(p + ANIM_PROGRESS);

    float progress = 0.0f;
    int flags = 0;

    if (rateBits == 0) {
        goto sound_sync;
    }

    progress = (prevSeq != p[ANIM_SEQ])
                   ? *(float *)(p + ANIM_PROGRESS) + rate
                   : *(float *)(p + ANIM_PROGRESS) + weight * rate;

    if (weightBits == 0) {
        goto sound_sync;
    }

    seqRec = *(unsigned char **)(cls + p[ANIM_SEQ] * 4 + SEQ_TABLE);

    {
        unsigned int bits = *(unsigned int *)&progress;

        if (bits >= 0x3F7F0000u && bits <= 0x3F808000u) {
            progress = 1.0f;          /* snap band */
            goto advance_forward;
        }
        if (bits > 0x3F800000u) {
            goto advance_forward;
        }
        if ((int)bits < 0) {
            goto advance_backward;
        }
    }

    *(float *)(p + ANIM_PROGRESS) = progress;
    p[ANIM_RESULT] = (unsigned char)flags;
    if (soundWord == 0xFFFF) {
        return;
    }
    goto frame_events;

advance_forward:
    for (;;) {
        int leftFrame;
        int nextFrame;
        int fixedRate;
        unsigned char *leftPose;
        unsigned char *newPose;

        progress -= 1.0f;
        leftFrame = p[ANIM_FRAME];
        nextFrame = p[ANIM_FRAME] + 1;
        leftPose = *(unsigned char **)(p + ANIM_POSE);

        if (prevSeq != p[ANIM_SEQ]) {
            /* Resolving the blend: adopt the current sequence, publish the
             * sequence's event count, and drop the entry-time window so the event
             * search covers the whole tick. */
            int events = seqRec[SEQ_EVENTCOUNT];

            if (p[0x7E] & 0x04) {
                events = 0;
            }
            p[ANIM_EVENTS] = (unsigned char)events;
            soundWord = ((unsigned int)events << 16) | 0xFFFF;
            windowProgress = 0.0f;
            windowFrame = 0;
            prevSeq = p[ANIM_SEQ];
        }

        progress /= rate;
        flags |= TICK_ADVANCED;

        fixedRate = *(int *)(seqRec + SEQ_FIXED_RATE);
        newPose = *(unsigned char **)(seqRec + nextFrame * 4 + SEQ_FRAMES);
        if (nextFrame >= seqRec[SEQ_FRAMECOUNT]) {
            nextFrame = 0;
            flags |= TICK_WRAPPED;
            newPose = *(unsigned char **)(seqRec + SEQ_FRAMES);
        }

        rate = fixedRate ? *(float *)&fixedRate : *(float *)leftPose;
        progress *= rate;

        p[ANIM_PREV_SEQ] = prevSeq;
        p[ANIM_PREV_FRAME] = (unsigned char)leftFrame;
        p[ANIM_FRAME] = (unsigned char)nextFrame;
        *(unsigned char **)(p + ANIM_PREV_POSE) = leftPose;
        *(unsigned char **)(p + ANIM_POSE) = newPose;
        *(float *)(p + ANIM_RATE) = rate;
        *(float *)(p + ANIM_PROGRESS) = progress;

        if (*(unsigned int *)&progress <= 0x3F800000u) {
            break;
        }
    }
    p[ANIM_RESULT] = (unsigned char)flags;
    if (soundWord == 0xFFFF) {
        return;
    }
    goto frame_events;

advance_backward:
    for (;;) {
        int leftFrame;
        int prevFrame;
        int fixedRate;
        unsigned char *oldPrevPose;
        unsigned char *newPose;

        progress /= rate;
        leftFrame = p[ANIM_PREV_FRAME];
        prevFrame = p[ANIM_PREV_FRAME] - 1;
        oldPrevPose = *(unsigned char **)(p + ANIM_PREV_POSE);
        flags |= TICK_ADVANCED;

        fixedRate = *(int *)(seqRec + SEQ_FIXED_RATE);
        if (prevFrame < 0) {
            prevFrame = seqRec[SEQ_FRAMECOUNT] - 1;
            flags |= TICK_WRAPPED;
        }
        newPose = *(unsigned char **)(seqRec + prevFrame * 4 + SEQ_FRAMES);

        rate = fixedRate ? *(float *)&fixedRate : *(float *)newPose;
        progress = progress * rate + 1.0f;

        *(unsigned char **)(p + ANIM_PREV_POSE) = newPose;
        p[ANIM_PREV_FRAME] = (unsigned char)prevFrame;
        p[ANIM_FRAME] = (unsigned char)leftFrame;
        *(unsigned char **)(p + ANIM_POSE) = oldPrevPose;
        *(float *)(p + ANIM_RATE) = rate;
        *(float *)(p + ANIM_PROGRESS) = progress;

        if ((int)*(unsigned int *)&progress >= 0) {
            break;
        }
    }
    p[ANIM_RESULT] = (unsigned char)flags;
    if (soundWord == 0xFFFF) {
        return;
    }

frame_events:
    p[ANIM_RESULT] = (unsigned char)flags;
    if (prevSeq == p[ANIM_SEQ]) {
        int remaining = (int)(soundWord >> 16);

        if (remaining > 0) {
            int newPos = (p[ANIM_PREV_FRAME] << 4) + (int)(progress * 16.0f);
            int oldPos = (windowFrame << 4) + (int)(windowProgress * 16.0f);

            if (newPos - oldPos > 0) {
                const unsigned char *ev =
                    seqRec + SEQ_FRAMES + seqRec[SEQ_FRAMECOUNT] * 4;

                oldPos += 1;
                while (remaining > 0) {
                    int at = *(unsigned short *)(ev + EVENT_AT);

                    remaining -= 1;
                    if (at >= oldPos && at <= newPos) {
                        /* Tail call -- at most one event fires per tick. */
                        vaSoundMobyPlayFunc_Metropolis(
                            *(unsigned short *)(ev + EVENT_SOUND), 0, m);
                        return;
                    }
                    ev += 4;
                }
            }
        }
    }

sound_sync:
    p[ANIM_RESULT] = (unsigned char)flags;
    if ((soundWord & 0xFFFF) == 0xFFFF) {
        return;
    }
    if (((soundWord >> 8) & 0xFF) == 0xFF
        && ((((unsigned int)(char *)m >> 8) & 3) != (g_mobyAnimSoundStagger & 3))) {
        return;
    }
    mobyAnimSyncLoopedSoundHandle_Metropolis(m);
}
