// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern int *D_002412A0;
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern void uiApplyPlayerStatusSoloMeterLayout_Metropolis(void);
extern void uiApplyPlayerStatusMultiMeterLayout_Metropolis(void);

void uiApplyPlayerStatusBaseLayout_Metropolis(void)
{
    vaWidgetSetPosition_Metropolis(0x20006, 0.076f,  0.08885f);
    vaWidgetSetPosition_Metropolis(0x20007, 0.074f,  0.189f);
    vaWidgetSetPosition_Metropolis(0x20008, 0.074f,  0.258f);
    vaWidgetSetScale_Metropolis(0x20006, 0.0577499978f, 0.0710769221f);
    vaWidgetSetScale_Metropolis(0x20007, 0.0405999981f, 0.0499692298f);
    vaWidgetSetScale_Metropolis(0x20008, 0.0405999981f, 0.0499692298f);
    vaWidgetSetPosition_Metropolis(0x20005, 0.3235f, 0.058f);
    vaWidgetSetScale_Metropolis(0x20005, 1.1f,    1.1f);
    if (*D_002412A0 != 1)
        vaWidgetSetScale_Metropolis(0x20005, 0.5f, 0.5f);   /* overwrites 1.1 */
    vaWidgetSetPosition_Metropolis(0x20011, 0.412f, 0.422f);
    vaWidgetSetPosition_Metropolis(0x20010, 0.412f, 0.422f);
    vaWidgetSetScale_Metropolis(0x20011, 0.8f,   0.78f);
    vaWidgetSetScale_Metropolis(0x20010, 0.8f,   0.78f);
    vaWidgetSetPosition_Metropolis(0x20012, 0.074f, 0.224f);
    vaWidgetSetScale_Metropolis(0x20012, 0.05f,  0.005f);
    vaWidgetSetPosition_Metropolis(0x2000b, 0.124f, 0.073f);
    vaWidgetSetScale_Metropolis(0x2000b, 0.0f,   0.0f);

    if (*D_002412A0 == 1)
        uiApplyPlayerStatusSoloMeterLayout_Metropolis();
    else
        uiApplyPlayerStatusMultiMeterLayout_Metropolis();
}
