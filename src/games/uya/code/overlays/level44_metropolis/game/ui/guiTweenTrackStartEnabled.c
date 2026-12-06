/* shelf-compile-profile: shared */

struct GuiTweenTrack {
    int pad[6];
    float f18;
    int pad2[3];
    unsigned char f28;
};

float guiTweenTrackStartEnabled_Metropolis(struct GuiTweenTrack *track)
{
    float old = track->f18;

    track->f18 = 1.0f;
    track->f28 = 1;
    return old;
}
