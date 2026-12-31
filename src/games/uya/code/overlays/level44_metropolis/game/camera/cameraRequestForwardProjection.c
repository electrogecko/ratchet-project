// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {char pad[80]; char *camera;} Slot;
extern char g_playerCameraBlocks[];
extern void cameraUpdateForwardProjectionRequest_Metropolis(char *, float);

void cameraRequestForwardProjection_Metropolis(int slot, float distance, float rate)
{
    char *camera = ((Slot *)(g_playerCameraBlocks + slot * 0x460))->camera;
    if (!*(short *)(camera + 0x86) && distance != 0.0f) {
        char *state = *(char **)(camera + 0x70);
        *(float *)(state + 0x1f4) = distance;
        cameraUpdateForwardProjectionRequest_Metropolis(camera, rate);
    }
}
