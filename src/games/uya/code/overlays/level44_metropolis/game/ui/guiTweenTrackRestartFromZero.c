// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

struct GuiTweenTrack {
    int pad[6];
    float f18;
    int pad2[3];
    unsigned char f28;
};

float func_004C84E8(struct GuiTweenTrack *track)
{
    float old = track->f18;

    track->f18 = 0.0f;
    track->f28 = 1;
    return old;
}
