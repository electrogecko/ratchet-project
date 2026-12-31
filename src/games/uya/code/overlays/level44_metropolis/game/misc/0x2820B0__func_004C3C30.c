// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_shieldEffectSlotB
extern float g_shieldEffectSlotA;
extern int g_shieldEffectSlotB;

void func_004C3C30(int level)
{
    if (level == 7)
    {
        g_shieldEffectSlotA = 750.0f;
    }
    else if (level == 6)
    {
        g_shieldEffectSlotA = 675.0f;
    }
    else if (level == 5)
    {
        g_shieldEffectSlotA = 600.0f;
    }
    else if (level == 4)
    {
        g_shieldEffectSlotA = 525.0f;
    }
    else if (level == 3)
    {
        g_shieldEffectSlotA = 450.0f;
    }
    else if (level == 2)
    {
        g_shieldEffectSlotA = 375.0f;
    }
    else if (level == 1)
    {
        g_shieldEffectSlotA = 300.0f;
    }
    else
    {
        g_shieldEffectSlotA = 225.0f;
    }
    g_shieldEffectSlotB = 0;
}
