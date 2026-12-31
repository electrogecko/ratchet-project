// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void matrixInitIdentity4x4_Metropolis(float *);
extern void guiEmitAnimDrawPackets_Metropolis(float *, float, float, int, float, float *);
void guiDrawAnimAtFrame_Metropolis(float *anim, float x, float y, float width, float height, int color, float angle)
{
    float m[16];
    if (color >> 24) {
        matrixInitIdentity4x4_Metropolis(m);
        m[0] = width * anim[3];
        m[10] = height * anim[3];
        guiEmitAnimDrawPackets_Metropolis(anim, x, y, color, angle, m);
    }
}

