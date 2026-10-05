/* shelf-compile-profile: opt_stack */

/* Camera Subsystem: Scripted Mode and Target Blending
 *
 * cameraUpdateScriptedModeAndTargetBlend_Metropolis:
 *   Updates the camera's scripted mode handler via cameraUpdateScriptedMode.
 *   Checks if the target sub-state pointer (*(cam + 0x70) + 0xE0) has a non-zero
 *   active flag at offset +0x40. If active, clears the tracking latch at cam[0x89]
 *   and commits a 50% target position blend (weight = 0.5f) using the camera's
 *   blended context vector at cam + 0x30 and target object at *(cam + 0x94).
 */

void cameraUpdateScriptedMode_Metropolis(void *cam);
void cameraCommitBlendedContextVector_Metropolis(void *target, void *contextVec, float blendWeight);

void cameraUpdateScriptedModeAndTargetBlend_Metropolis(char *cam);

void cameraUpdateScriptedModeAndTargetBlend_Metropolis(char *cam)
{
    char *sub = *(char **)(cam + 0x70) + 0xE0;
    cameraUpdateScriptedMode_Metropolis(cam);
    if (*(int *)(sub + 0x40) != 0) {
        cam[0x89] = 0;
        cameraCommitBlendedContextVector_Metropolis(*(void **)(cam + 0x94), cam + 0x30, 0.5f);
    }
}
