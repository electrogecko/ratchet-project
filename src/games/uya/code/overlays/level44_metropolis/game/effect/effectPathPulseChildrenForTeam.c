// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    int pad[12], count109f, count1a1b, count19f6;
} Path;

typedef struct {
    char pad[32];
    unsigned char state, pad2[71];
    void *data;
} Moby;

extern Moby *effectPathFindInactiveChildByOClass_Metropolis(Moby *, int);

void effectPathPulseChildrenForTeam_Metropolis(Moby *obj, int team)
{
    Path *path = obj->data;
    int count109f = path->count109f;
    int count19f6 = path->count19f6;
    int count1a1b = path->count1a1b;
    int i;
    register Moby *child __asm__("$4");
    int *p;

    if (count109f > 0) {
        for (i = 0; i < count109f; ++i) {
            child = effectPathFindInactiveChildByOClass_Metropolis(obj, 0x109f);
            __asm__ ("" : "+r"(child));
            if (!child)
                break;
            child->state = 39;
            p = child->data;
            p[696 / 4] = team;
            p[844 / 4] = p[984 / 4];
        }
    }

    if (count19f6 > 0) {
        int *other;

        for (i = 0; i < count19f6; ++i) {
            child = effectPathFindInactiveChildByOClass_Metropolis(obj, 0x19f6);
            __asm__ ("" : "+r"(child));
            if (!child)
                break;
            child->state = 39;
            other = child->data;
            other[448 / 4] = 500;
            other[416 / 4] = team;
        }
    }

    if (count1a1b > 0) {
        for (i = 0; i < count1a1b; ++i) {
            child = effectPathFindInactiveChildByOClass_Metropolis(obj, 0x1a1b);
            __asm__ ("" : "+r"(child));
            if (!child)
                break;
            child->state = 39;
            p = child->data;
            p[684 / 4] = team;
            p[744 / 4] = p[776 / 4];
        }
    }
}
