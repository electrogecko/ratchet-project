// shelf-compile-profile: g8_opt_stack_loopargs_ps2eeas_g8

#include "metropolis_track.h"

extern void trackLoopLoadCallback_Metropolis(int handle, unsigned long context);

void trackStartLoopingSlot_Metropolis(int track, int flags, int volume)
{
    TrackState *state = &D_002257E0;
    long start, end;

    if (state->loop.handle)
        return;
    if (!D_001F0B80.tracks[track].offset)
        return;

    start = D_001F0B80.tracks[track].offset + D_001F0B80.base;
    end = D_001F0B80.tracks[track + 1].offset + D_001F0B80.base;
    state->loop.handle = -1;
    state->loop.state = 1;
    state->loop.format = 10;
    state->loop.frequency = 48000;
    state->loop.flags = flags;
    state->loop.track = track;
    state->loop.volume = volume;
    state->loop.phase = 0;

    func_194858((int)start, (int)end, 0, 0, (short)volume, 0, 1, 0, 0, 1,
                trackLoopLoadCallback_Metropolis, (unsigned long)(unsigned int)&state->loop);
}
