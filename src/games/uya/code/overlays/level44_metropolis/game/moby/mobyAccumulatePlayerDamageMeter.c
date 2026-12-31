// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas_g0

extern unsigned char g_mobyDamageMeters[];
extern int g_mobyDamageMeterOwner[2];

void mobyAccumulatePlayerDamageMeter_Metropolis(int owner, int meterIndex, float amount)
{
    unsigned char *meter = g_mobyDamageMeters + (unsigned int)meterIndex * 4;
    int i;

    for (i = 0; i < 2; i++) {
        if (g_mobyDamageMeterOwner[i] == owner) {
            float scaled = amount * 32.0f;
            int value = *(int *)meter;
            *(int *)meter = value + (int)scaled;
        }
        meter += 0x270;
    }
}
