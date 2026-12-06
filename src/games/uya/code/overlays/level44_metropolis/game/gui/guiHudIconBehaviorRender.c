/* shelf-compile-profile: g8_opt_stack */

extern unsigned char D_001D9B0C;
extern unsigned int D_001D9B10;
extern int hudTextureResolveFrameIndex_Metropolis(int messageId, int frame);
extern void hudTextureDrawFrameQuadColored_Metropolis(int frame, int x, int y, int w, int h, unsigned int *corners);

void guiHudIconBehaviorRender_Metropolis(void *behaviour)
{
    char *b = (char *)behaviour;
    unsigned int corners[4];
    float *cell, *pos, *scale;
    int frame;

    if (**(float **)(b + 0x10) == 0.0f) {
        return;
    }

    if (D_001D9B0C != 0) {
        unsigned int *color = *(unsigned int **)(b + 0x0c);
        *color = (*color & 0xff000000u) | (D_001D9B10 & 0x00ffffffu);
    }

    corners[0] = **(unsigned int **)(b + 0x0c);
    corners[1] = **(unsigned int **)(b + 0x0c);
    corners[2] = **(unsigned int **)(b + 0x0c);
    corners[3] = **(unsigned int **)(b + 0x0c);

    cell = *(float **)(b + 0x28);
    frame = hudTextureResolveFrameIndex_Metropolis((int)cell[0], (int)cell[1]);

    pos = *(float **)(b + 0x00);
    scale = *(float **)(b + 0x04);
    hudTextureDrawFrameQuadColored_Metropolis(frame, (int)pos[0], (int)pos[1], (int)scale[0], (int)scale[1], corners);
}
