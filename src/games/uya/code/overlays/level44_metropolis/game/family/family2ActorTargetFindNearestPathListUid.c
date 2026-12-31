// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[16];
    float position[4];
    unsigned char state;
    char pad1[137];
    short oClass;
    char pad2[84];
} Moby;

extern short *D_0028EAA0[];
extern int D_00248618;
extern Moby *D_002485DC;
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int vaGuberGetUID_Metropolis(Moby *);

int family2ActorTargetFindNearestPathListUid_Metropolis(int uid, float range, Moby *source, unsigned char list)
{
    short *entry = D_0028EAA0[list];
    Moby *best = 0;
    float nearest = 99999.0f;

    /* The high bit on each packed index marks the end of its path. */
    while (list != 255 && list <= D_00248618 && entry &&
           (entry[-1] >= 0 || entry == D_0028EAA0[list])) {
        Moby *moby = D_002485DC + (*entry & 0x7fff);
        int valid;
        float distance;

        if (!moby)
            break;
        if (moby->oClass == 0x1a63)
            valid = (unsigned)(moby->state - 2) < 4;
        else
            valid = (unsigned)(moby->state - 2) < 3;
        if (valid) {
            distance = vecDistanceSquared_Metropolis(source->position, moby->position);
            if (distance < nearest) {
                nearest = distance;
                best = moby;
            }
        }
        ++entry;
    }

    if (best) {
        if (nearest > range * 0.75f)
            return -1;
        return vaGuberGetUID_Metropolis(best);
    }
    return -1;
}
