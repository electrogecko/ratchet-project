/* shelf-compile-profile: opt_stack_nosplit */
typedef int s32;
typedef float f32;

extern f32 D_00247E90[4];

void splitScreenRankViewSlotsByFrameAge_Metropolis(s32 arg0, s32 *arg1) {
    s32 i, j;

    for (i = 0; i < 4; i++) {
        f32 best = 1000000.0f;
        s32 best_idx = -1;
        for (j = 0; j < 4; j++) {
            if (D_00247E90[j] < best) {
                best = D_00247E90[j];
                best_idx = j;
            }
        }
        arg1[i] = best_idx;
        D_00247E90[best_idx] = 1000000.0f;
    }
}
