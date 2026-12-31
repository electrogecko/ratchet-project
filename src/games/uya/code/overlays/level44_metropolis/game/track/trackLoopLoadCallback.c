// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7CF8

typedef struct {
    int handle;
    short track, paramA, paramB, state;
} LoopSlot;

typedef struct {
    unsigned char reserved[68];
    LoopSlot loop;
} TrackState;

extern TrackState D_002257E0;
extern int D_001D7CF8;
extern void trackStartLoopingSlot_Metropolis(int track, int paramB, int paramA);

void trackLoopLoadCallback_Metropolis(int handle, unsigned long context)
{
    /* The callback passes the slot address in the low word. */
    LoopSlot *slot = (LoopSlot *)(int)context;

    if (slot) {
        slot->handle = handle;
        if (handle) {
            if (slot->state == 1)
                slot->state = 2;
        } else if (!D_001D7CF8) {
            trackStartLoopingSlot_Metropolis(D_002257E0.loop.track,
                                             D_002257E0.loop.paramB,
                                             D_002257E0.loop.paramA);
        } else {
            slot->state = 0;
        }
    }
}
