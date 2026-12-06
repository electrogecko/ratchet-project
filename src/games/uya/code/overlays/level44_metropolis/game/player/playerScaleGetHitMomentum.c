/* shelf-compile-profile: opt_stack */
typedef int s32;
typedef float f32;

extern void playerScaleMovementSpaceXY_Metropolis(void *player, void *a1, void *a2, f32 xy);
extern void playerScaleMovementSpaceZ_Metropolis(void *player, void *a1, void *a2, f32 z);
extern void playerSetMovementSpaceVectorLength_Metropolis(void *player, void *a1, void *a2, f32 xy);
extern void playerSetMovementSpaceZ_Metropolis(void *player, void *a1, void *a2, f32 z);

void playerScaleGetHitMomentum_Metropolis(void *player, void *vec, s32 scaleMode, f32 xy, f32 z) {
    if (scaleMode != 0) {
        playerScaleMovementSpaceXY_Metropolis(player, vec, vec, xy);
        playerScaleMovementSpaceZ_Metropolis(player, vec, vec, z);
    } else {
        playerSetMovementSpaceVectorLength_Metropolis(player, vec, vec, xy);
        playerSetMovementSpaceZ_Metropolis(player, vec, vec, z);
    }
}
