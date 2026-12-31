// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    char pad[17];
    u8 flags;
} Sequence;

typedef struct {
    UyaQuadword pose;
    char pad[20];
    struct { int pad[18]; Sequence *array[256]; } *sequences;
    char pad1[24];
    u8 slot, duration, current, next;
    float frame;
    char pad2[36];
    u8 flags, pad3[17], mode, pad4;
    UyaQuadword previous;
    char pad5[25];
    u8 last;
} Moby;

typedef struct {
    char pad[1552];
    float rate, step;
    int flags, changed, delay, time;
    char pad1[5085];
    u8 locked;
    char pad2[2626];
    int anim;
    char pad3[216];
    Moby *moby;
} Player;

extern UyaQuadword D_0026D7C0[];
extern int mobyAnimBlendRegistryAcquireSlot_Metropolis(Moby *);
extern void mobyAnimBuildTransitionScratchPose_Metropolis(Moby *, int);
extern void func_1264E0(int);
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *);
extern void mobyAnimPlaySequenceFrameSounds_Metropolis(Moby *, int, unsigned short);
extern void playerClearPendingAnimFrameWindow_Metropolis(Player *);
extern void playerResolvePendingWeaponSwitch_Metropolis(Player *);

void playerTransitionAnim_Metropolis(Player *p, int anim, int duration, int flags, float speed)
{
    Moby *m = p->moby;
    register int slot __asm__("$17");

    if (p->flags & 2)
        m->frame = 0.0f;

    slot = mobyAnimBlendRegistryAcquireSlot_Metropolis(m);
    if (slot >= 0) {
        unsigned sentinel;

        mobyAnimBuildTransitionScratchPose_Metropolis(m, slot | 0x300);
        func_1264E0(0);
        D_0026D7C0[slot] = m->pose;
        sentinel = 255;
        if (m->current != sentinel)
            m->last = m->current;
        /* The second copy also runs for a non-sentinel current animation. */
        D_0026D7C0[slot] = m->previous;
        m->current = sentinel;
        m->slot = slot;
    }

    m->duration = duration;
    m->next = anim;
    mobyAnimRefreshFramePointers_Metropolis(m);
    if (duration > 0 && duration <= 11 && !(flags & 8))
        mobyAnimPlaySequenceFrameSounds_Metropolis(m, anim, duration);

    p->rate = 1.0f;
    if (speed > 0.0f) {
        p->step = 1.0f / speed;
        m->frame = 0;
        p->delay = -1;
    } else {
        p->step = 1.0f;
        p->time = 0;
        p->delay = (int)-speed - 1;
        m->frame = 0;
    }

    playerClearPendingAnimFrameWindow_Metropolis(p);
    m->flags = m->sequences->array[anim]->flags;
    if (flags & 16)
        m->mode |= 4;
    else
        m->mode &= ~4;

    p->changed = 1;
    if (!p->locked && anim != p->anim)
        playerResolvePendingWeaponSwitch_Metropolis(p);
}
