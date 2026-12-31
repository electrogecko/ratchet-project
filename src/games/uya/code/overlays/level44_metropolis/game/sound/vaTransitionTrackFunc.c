// shelf-compile-profile: g8_opt_stack_transitionargs_ps2eeas_g8

#include "metropolis_track.h"

extern void func_00487A08(int handle, unsigned long context);

int vaTransitionTrackFunc_Metropolis(int track, int index, int flags, int volume)
{
    TrackState *state = &D_002257E0;
    long start, end;

    if (state->transition.handle)
        return 0;
    if (!D_001F0B80.tracks[index].offset)
        return 0;

    start = D_001F0B80.tracks[index].offset + D_001F0B80.base;
    state->transition.flags = flags;
    state->transition.handle = -1;
    state->transition.track = track;
    state->transition.state = 1;
    state->transition.format = 10;
    state->transition.frequency = 48000;
    state->transition.volume = volume;
    state->transition.phase = 1;

    func_194858((int)start, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                func_00487A08, (unsigned long)(unsigned int)&state->transition);
    return 1;
}
