/* shelf-compile-profile: shared */

void trackResolveLoadMode_Metropolis(int trackId, int *outMode) {
    if (trackId < 0x1770) {
        goto label;
    }
    *outMode = 6;
    return;
label:
    *outMode = 2;
}
