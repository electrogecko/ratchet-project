/* shelf-compile-profile: shared */

struct GuiVec4 {
    float x;
    float y;
    float z;
    float w;
};

struct GuiTweenTrackKf {
    unsigned char pad[48];
    struct GuiVec4 kf[4];
    float times[4];
};

void guiTweenTrackSetKeyframeVector_Metropolis(struct GuiTweenTrackKf *track, int index, float time, float x, float y, float z, float w)
{
    track->kf[index].x = x;
    track->kf[index].y = y;
    track->kf[index].z = z;
    track->kf[index].w = w;
    track->times[index] = time;
}
