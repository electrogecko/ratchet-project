extern int D_1A4560[];
extern int D_00247E88, D_002412A8;
extern int D_00240578, D_0024057C, D_00248048;
extern unsigned short D_200628[];
extern void vaModeRequestChange_Metropolis(int, int, int, int, int);
extern void vaSetupGifPaging_Metropolis(int);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern int hudTextureResolveFrameIndex_Metropolis(int, int);
extern void hudTextureDrawFrameQuad_Metropolis(int, int, int, int, int, int);
extern int vaGetFrameTex_Metropolis(int);
extern void hudTextureDrawFrameQuadRotated_Metropolis(float, float, float, float, float, int, int, int);
extern void vaDoGifPaging_Metropolis(void);

void modeUpdateTransitionPromptOverlay_Metropolis(void)
{
    int frame;
    int period;
    float angle;

    if ((unsigned)(D_1A4560[87] - 15) >= 2 && D_1A4560[89] != 15 && !D_00247E88)
        return;

    if (D_1A4560[91] || D_1A4560[4]) {
        D_1A4560[95] = 0;
        D_00240578 = 24;
        D_0024057C = 64;
        D_00247E88 = 0;
        if (!D_002412A8)
            vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        else
            vaModeRequestChange_Metropolis(4, 2, 1, 0, 0);
        return;
    }

    if (D_00247E88 == -1) {
        if (!D_002412A8) {
            if (!D_200628[144])
                D_200628[144] = 1;
            D_00247E88 = 0;
        }
        return;
    }

    if (!D_002412A8 && !D_200628[144]) {
        vaModeRequestChange_Metropolis(4, 1, 2, 0, 0);
        D_00247E88 = -1;
        return;
    }

    if ((unsigned)(D_1A4560[87] - 15) < 2 || D_1A4560[89] == 15)
        D_00247E88 = 30;
    else
        D_00247E88--;

    period = 55;
    vaSetupGifPaging_Metropolis(0);
    vaVU0_addGSRegister_Metropolis(71, 0x2004b);
    frame = hudTextureResolveFrameIndex_Metropolis(30045, 0);
    hudTextureDrawFrameQuad_Metropolis(frame, 425, 250, 64, 64, 128);

    angle = (D_00248048 % period) * -6.2831853f / period;
    frame = hudTextureResolveFrameIndex_Metropolis(30045, 1);
    hudTextureDrawFrameQuadRotated_Metropolis(
        7312.f, 4512.f, 272.f, 272.f, angle, 64, 64,
        vaGetFrameTex_Metropolis(frame));
    vaDoGifPaging_Metropolis();

    if (D_00240578 == 3)
        D_00247E88 = 0;
}
