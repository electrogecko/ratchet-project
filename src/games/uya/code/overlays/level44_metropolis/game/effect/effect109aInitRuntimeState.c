// shelf-compile-profile: g8_opt_stack_fpu1_divscale_ps2eeas_g8

typedef unsigned char u8;
extern void mobyAttitudeSetControllerTuning_Metropolis(u8 *, float, float, float, float);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void mobyAnimBlendToSequence_Metropolis(u8 *, int, int, int);

int effect109aInitRuntimeState_Metropolis(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 104);

    data[368] = 4;
    data[424] = 3;
    *(float *)(data + 400) = 0.5f;
    *(float *)(data + 404) = 0.5f;
    *(float *)(data + 412) = 0.15f;
    data[471] = 1;
    *(int *)(data + 476) = -1;
    *(float *)(data + 112) = 0.7f;
    *(float *)(data + 116) = 0.5f;
    *(float *)(data + 120) = 0.5f;
    *(float *)(data + 124) = 1.0f;
    *(float *)(data + 128) = 1.4835298f;
    *(float *)(data + 160) = 0.34906584f;
    *(float *)(data + 156) = 0.0082777776f;
    *(int *)(data + 172) = -1;
    mobyAttitudeSetControllerTuning_Metropolis(obj, 0.0125f, 0.3166667f,
                                               0.0069813174f, 0.20943953f);

    if (!*(short *)(data + 52)) {
        *(float *)(data + 48) = 1.0f;
        *(short *)(data + 52) = 1;
    }
    *(float *)(data + 64) = 0.2f;
    obj[48] = 255;
    *(short *)(obj + 50) = 255;
    mobySetStateAndRememberPrevious_Metropolis(obj, 5, 4);

    *(float *)(data + 724) = *(float *)(*(u8 **)(obj + 36) + 36) / 60.0f;
    *(float *)(data + 728) = *(float *)(*(u8 **)(obj + 36) + 36);
    *(float *)(obj + 44) = *(float *)(*(u8 **)(obj + 36) + 36) / 60.0f;
    if (obj[67])
        mobyAnimBlendToSequence_Metropolis(obj, 0, 0, 0);
    return 0;
}
