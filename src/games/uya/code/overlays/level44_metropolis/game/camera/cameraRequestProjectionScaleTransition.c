// shelf-compile-profile: g8_opt_stack_fpu2_eeas_loop6_g0

extern unsigned char D_24A040[][0x460];

void cameraRequestProjectionScaleTransition_Metropolis(
    int index, float scale, float x, float y, float z, int frames, int mode)
{
    unsigned char *camera = D_24A040[index];

    switch (mode) {
    case 0:
        *(float *)(camera + 0x424) = scale;
        camera[0x439] = 1;
        camera[0x438] = 0;
        break;
    case 1:
    case 2:
        if (frames == 0) {
            *(float *)(camera + 0x424) = scale;
            camera[0x438] = 0;
        } else {
            *(float *)(camera + 0x440) = *(float *)(camera + 0x428);
            camera[0x438] = mode;
            *(short *)(camera + 0x43A) = frames;
            *(float *)(camera + 0x43C) = 1.0f / frames;
        }
        camera[0x439] = 1;
        break;
    case 3:
        camera[0x438] = mode;
        *(float *)(camera + 0x424) = scale;
        camera[0x439] = 1;
        *(float *)(camera + 0x42C) = x;
        *(float *)(camera + 0x430) = y;
        *(float *)(camera + 0x434) = z;
        break;
    }
}
