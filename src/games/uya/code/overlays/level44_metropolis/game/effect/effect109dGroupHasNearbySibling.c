/* shelf-compile-profile: g8_opt_stack */

struct GroupData {
    int count;
    char pad[16 - 4];
    char *siblings[1];
};

struct Effect {
    char pad[104];
    struct GroupData *data;
};

extern float D_001DBF04;

extern float vecDistance3_Metropolis(char *, char *);

int effect109dGroupHasNearbySibling_Metropolis(struct Effect *e, char *target) {
    struct GroupData *d = e->data;
    int i;
    if (!target) {
        return 0;
    }
    for (i = 0; i < d->count; i++) {
        char *s = d->siblings[i];
        if (s && s != target) {
            if (vecDistance3_Metropolis(s + 16, target + 16) < D_001DBF04) {
                return 1;
            }
        }
    }
    return 0;
}
