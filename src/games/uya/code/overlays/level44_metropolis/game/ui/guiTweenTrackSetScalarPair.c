/* shelf-compile-profile: shared */

struct GuiTweenTrackPair {
    float a[3];
    float b[3];
};

void guiTweenTrackSetScalarPair_Metropolis(struct GuiTweenTrackPair *track, int index, float x, float y)
{
    track->a[index] = x;
    track->b[index] = y;
}
