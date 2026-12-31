// shelf-compile-profile: g8_opt_stack_outstores_ps2eeas_g8

#include "metropolis_track.h"

extern void func_00487A58(int handle, unsigned long context);

void trackQueueNextImmediate_Metropolis(int track, int flags, int volume)
{
    TrackState *state = &D_002257E0;
    long start, end;

    if (state->loop.state == 9 || !state->loop.handle || state->loop.handle == 0xffffffffu)
        return;
    if (!D_001F0B80.tracks[track + 1].offset)
        return;

    start = D_001F0B80.tracks[track + 1].offset + D_001F0B80.base;
    end = D_001F0B80.tracks[track].offset + D_001F0B80.base;
    state->loop.state = 9;
    state->loop.flags = flags;
    state->loop.format = 10;
    state->loop.frequency = 48000;
    state->loop.track = track;
    state->loop.volume = volume;
    state->loop.phase = 0;

    func_194858((int)start, (int)end, 0, 0, (short)volume, 0, 1,
                state->loop.handle, 0, 8, func_00487A58, (unsigned long)(unsigned int)&state->loop);
}
