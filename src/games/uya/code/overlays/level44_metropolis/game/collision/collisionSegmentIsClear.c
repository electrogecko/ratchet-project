/* shelf-compile-profile: g8_opt_stack */
typedef int u128 __attribute__((mode(TI)));

int collisionClipSegmentAgainstStaticPolygonList_Metropolis(void *, void *, u128 *);
int collisionClipSegmentAgainstStaticEdgeList_Metropolis(void *, void *, u128 *);

int collisionSegmentIsClear_Metropolis(void *a0, void *a1, u128 *out) {
    u128 tmp;

    if (out != 0) {
        int r1 = collisionClipSegmentAgainstStaticPolygonList_Metropolis(a0, a1, &tmp);
        int r2 = collisionClipSegmentAgainstStaticEdgeList_Metropolis(a0, &tmp, &tmp);
        *out = tmp;
        return r1 & r2;
    }
    if (collisionClipSegmentAgainstStaticPolygonList_Metropolis(a0, a1, 0) != 0 &&
        collisionClipSegmentAgainstStaticEdgeList_Metropolis(a0, a1, 0) != 0) {
        return 1;
    }
    return 0;
}
