// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[16];
    float position[4];
    char pad1[224];
} Moby;
typedef struct {
    int first, second;
    int list;
} Path;
typedef struct {
    int pad[16];
    int mobys[8], nodes[8];
    int pad1[2];
    int owners[8], teams[8];
} Links;
extern Moby *D_002485DC;
extern Path D_0033FB30[30];
extern struct { char pad[524]; Links *links; } D_0034F2E0;
extern float vecDistanceSquared_Metropolis(float *, float *);
/* ProDG passes the range independently in f12. This call site
 * schedules the float before the UID in a0. */
extern int lookupPath(float, int, Moby *, unsigned char)
    __asm__("family2ActorTargetFindNearestPathListUid_Metropolis");

int family2ActorTargetFindPathFallbackUid_Metropolis(float range, int uid, Moby *source)
{
    int i;

    /* This lookup scans only the first half of the 30-row table. */
    for (i = 0; i < 15; i++) {
        int result;
        if (D_0033FB30[i].first == -1 && D_0033FB30[i].second == -1)
            return -1;

        if (D_0033FB30[i].first != -1) {
            if (D_0034F2E0.links->owners[D_0033FB30[i].first] != uid &&
                vecDistanceSquared_Metropolis(source->position,
                    D_002485DC[D_0034F2E0.links->mobys[D_0033FB30[i].first]].position) < range) {
                result = lookupPath(range, uid, source, D_0033FB30[i].list);
                if (result != -1 && result != 0)
                    return result;
            }
        } else if (D_0033FB30[i].second != -1) {
            if (D_0034F2E0.links->teams[D_0033FB30[i].second] != uid &&
                vecDistanceSquared_Metropolis(source->position,
                    D_002485DC[D_0034F2E0.links->nodes[D_0033FB30[i].second]].position) < range)
                /* A secondary lookup returns even a failed result. */
                return lookupPath(range, uid, source, D_0033FB30[i].list);
        }
    }
    return -1;
}
