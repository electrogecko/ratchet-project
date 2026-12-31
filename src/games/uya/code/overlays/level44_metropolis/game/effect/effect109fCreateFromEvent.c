// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5A1C

typedef unsigned char u8;
typedef unsigned short u16;

extern int D_001D5A1C;
extern int family2ObjectIsLocalOwner_Metropolis(int *);
extern u8 *family2ObjectCreateOrReuseMoby_Metropolis(int, int, int, int, int);
extern void vaSoundPlayByOClassFunc_Metropolis(int, int, u8 *, int);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int, int);
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, float *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);
extern void effectPulseChildrenForParent_Metropolis(u8 *, int);
extern void attachedMoby10aePulseChildrenForParent_Metropolis(u8 *, int);

u8 *effect109fCreateFromEvent_Metropolis(int owner, int unused, int *event)
{
    int *data = event + 2;
    int id = event[6];
    int local = family2ObjectIsLocalOwner_Metropolis(event);
    u8 *obj = family2ObjectCreateOrReuseMoby_Metropolis(0x109f, data[1], event[1], local, id);

    if (obj) {
        u8 *p;
        register u8 *child __asm__("$6");
        int target;

        if (D_001D5A1C > 60)
            vaSoundPlayByOClassFunc_Metropolis(1, 0, obj, 0x109f);

        {
            register int count __asm__("$5") = 127;
            *(u16 *)(obj + 50) = count;
        }
        obj[48] = 127;
        *(u16 *)(obj + 52) |= 32;
        *(float *)(obj + 24) = collSampleRaisedPointLineHit_Metropolis((float *)(obj + 16), 0, 0, 0.5f);

        p = *(u8 **)(obj + 104);
        *(u8 **)(p + 28) = p + 112;
        *(u8 **)(p + 12) = p + 544;
        *(u8 **)(p + 0) = p + 48;
        *(u8 **)(p + 16) = p + 352;
        *(int *)(p + 880) = -1;
        obj[32] = 0;
        *(int *)(p + 864) = 0;
        *(int *)(p + 844) = 0;
        *(float *)(p + 48) = *(float *)(p + 976);
        *(int *)(p + 716) = 0;
        *(short *)(p + 52) = (int)*(float *)(p + 976);

        target = event[7];
        p[62] = 1;
        *(int *)(p + 696) = target;
        *(int *)(p + 876) = 0;
        *(int *)(p + 656) = 0;
        if (target != -1) {
            *(int *)(p + 752) = target;
            if (target >= 2)
                *(int *)(p + 752) = 6;
        }
        if (*(int *)(p + 752) != -1)
            family2ObjectRegisterActiveActorTarget_Metropolis(owner, *(int *)(p + 752));

        child = *(u8 **)(p + 624);
        if (child) {
            child += 16;
            mobyGetJointWorldPosition_Metropolis(obj, 0, (float *)child);
        }
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
        if (*(u8 **)(p + 624))
            mobyRefreshTransformBoundsAndGrid_Metropolis(*(u8 **)(p + 624));
        effectPulseChildrenForParent_Metropolis(obj, 0x109f);
        attachedMoby10aePulseChildrenForParent_Metropolis(obj, 0x109f);
    }
    return obj;
}
