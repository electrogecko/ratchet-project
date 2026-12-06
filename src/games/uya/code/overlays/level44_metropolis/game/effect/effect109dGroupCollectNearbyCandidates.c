/* shelf-compile-profile: g8_opt_stack */
extern float D_001DBE78;
extern void *D_25FA80[];
int vaCollMobysSphereFix_Metropolis(void *, int, void *, int, float);
int effect109dGroupCanAddChild_Metropolis(void *, void *, void *);

typedef struct {
    int count;
    int pad[3];
    void *items[8];
} CandList;

void effect109dGroupCollectNearbyCandidates_Metropolis(void *a0, CandList *a1, void *a2) {
    int count = vaCollMobysSphereFix_Metropolis((char *)a0 + 0x10, 0, a0, 0, D_001DBE78);
    int i;
    a1->count = 0;
    for (i = 0; i < count; i++) {
        if (effect109dGroupCanAddChild_Metropolis(a2, a0, D_25FA80[i])) {
            a1->items[a1->count] = D_25FA80[i];
            a1->count++;
            if (a1->count >= 8) break;
        }
    }
}
