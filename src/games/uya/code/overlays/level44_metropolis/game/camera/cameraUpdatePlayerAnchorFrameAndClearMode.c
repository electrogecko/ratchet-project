/* shelf-compile-profile: opt_stack */

/* Camera Subsystem: Player Anchor Collision Frame & Mission Object Mode
 *
 * cameraUpdatePlayerAnchorFrameAndClearMode_Metropolis:
 *   Updates the camera's player anchor collision frame via
 *   cameraUpdatePlayerAnchorCollisionFrame_Metropolis and clears the
 *   tracking mode state short at ctx + 0x7E.
 *
 * cameraUpdateMissionObjectMode_Metropolis:
 *   Updates mission object mode by computing the mission object frame
 *   and applying it to the camera context.
 */

void cameraUpdatePlayerAnchorCollisionFrame_Metropolis(void *cameraCtx);
void cameraComputeMissionObjectFrame_Metropolis(void *cameraCtx);
void cameraApplyMissionObjectFrame_Metropolis(void *cameraCtx);

void cameraUpdatePlayerAnchorFrameAndClearMode_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    cameraUpdatePlayerAnchorCollisionFrame_Metropolis(cameraCtx);
    *(short *)(cameraCtx + 0x7E) = 0;
}

void cameraUpdateMissionObjectMode_Metropolis(void *cameraCtx)
{
    cameraComputeMissionObjectFrame_Metropolis(cameraCtx);
    cameraApplyMissionObjectFrame_Metropolis(cameraCtx);
}
