// shelf-compile-profile: g8_ps2eeas

void lavaGunInitEffectTexState_Metropolis(char *p)
{
    *(unsigned long *)(p + 128) = 0xFF9000000260ULL;
    *(unsigned long *)(p + 112) = 0;
    *(float *)(p + 8)  = -1.f;
    *(float *)(p + 24) =  1.f;
    *(float *)(p + 40) = -1.f;
    *(float *)(p + 56) =  1.f;
    *(float *)(p + 4)  = -1.f;
    *(float *)(p + 20) = -1.f;
    *(float *)(p + 36) =  1.f;
    *(float *)(p + 52) =  1.f;
    *(int *)(p + 0)  = 0;
    *(int *)(p + 16) = 0;
    *(int *)(p + 32) = 0;
    *(int *)(p + 48) = 0;
    *(float *)(p + 12) = 1.f;
    *(float *)(p + 28) = 1.f;
    *(float *)(p + 44) = 1.f;
    *(float *)(p + 60) = 1.f;
}
