// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern volatile int D_001FC5D8[];
extern volatile int D_00240480;
extern void func_13A088(void *work, int page, int pitch, int format,
                        int left, int top, int right, int bottom);
extern void func_1264E0(int value);
extern void func_13A348(void *work, int frameBuffer);

void renderApplyScissorRect_Metropolis(int left, int top, int right, int bottom, int frameBuffer)
{
    int page, pitch;
    register int saved __asm__("$16") = frameBuffer;
    unsigned char work[112];
    register int rawPitch __asm__("$3") = D_00240480;
    int rawPage = D_001FC5D8[0];

    /* Keep the framebuffer live while narrowing the two display settings. */
    __asm__ ("" : "+r"(rawPitch) : "r"(saved));
    page = (short)(rawPage >> 8);
    pitch = (short)(rawPitch >> 6);

    func_13A088(work, page, pitch, 0x30,
                (short)left, (short)top, (short)right, (short)bottom);
    func_1264E0(0);
    func_13A348(work, saved);
}
