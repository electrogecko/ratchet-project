// shelf-compile-profile: g8_opt_stack_framesaves_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned short u16;
extern int *D_002412A0;
extern int *g_34f4ec[];
extern int family2ObjectIsLocalOwner_Metropolis(int *);
extern u8 *family2ObjectCreateOrReuseMoby_Metropolis(int, int, int, int, int);
extern void memFill32_Metropolis(void *, int, int);
extern void effectPulseChildrenForParent_Metropolis(u8 *, int);
extern void attachedMoby10aePulseChildrenForParent_Metropolis(u8 *, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effect109aCreateFromEvent_Metropolis(int unused, int arg, int *event)
{
    float *pos = (float *)(event + 6);
    int local = family2ObjectIsLocalOwner_Metropolis(event);
    register int id __asm__("$5");
    register int owner __asm__("$6");
    register int type __asm__("$4");
    register int value __asm__("$8");
    register int flag __asm__("$7");
    register int *data __asm__("$3") = event + 2;
    u8 *obj;

    owner = event[1];
    __asm__ ("" : "+r"(data) : "r"(owner));
    id = data[1];
    __asm__ volatile ("" : : "r"(id));
    flag = local;
    __asm__ volatile ("" : : "r"(flag) : "memory");
    value = event[12];
    type = 0x109a;
    obj = family2ObjectCreateOrReuseMoby_Metropolis(type, id, owner, flag, value);

    if (obj) {
        u8 *config = *(u8 **)(obj + 36);
        u8 *p;

        *(u16 *)(obj + 52) |= 32;
        *(u16 *)(obj + 52) &= ~0x41;
        *(u16 *)(obj + 52) |= *(u16 *)(config + 68) & 0x1000;
        *(int *)(obj + 152) = *(int *)(config + 16);
        memFill32_Metropolis(*(u8 **)(obj + 104), 0, 736);
        obj[48] = 127;
        *(u16 *)(obj + 50) = 127;

        p = *(u8 **)(obj + 104);
        *(float *)(obj + 16) = ((float *)event)[6];
        *(float *)(obj + 20) = pos[1];
        *(float *)(obj + 24) = pos[2];
        *(float *)(obj + 28) = pos[3];
        *(int *)(p + 696) = event[10];
        *(int *)(p + 684) = event[11];
        *(u8 **)(p + 28) = p + 112;
        *(u8 **)(p + 12) = p + 544;
        *(u8 **)(p + 0) = p + 48;
        *(u8 **)(p + 16) = p + 352;
        *(float *)(p + 580) = 35.0f;
        *(float *)(p + 588) = 32.0f;
        *(int *)(p + 168) |= 256;
        p[62] = 1;
        *(int *)(p + 576) = -1;
        *(int *)(p + 584) = -1;

        if (*(int *)(p + 696) != -1)
            *(int *)(p + 684) = *(int *)((u8 *)g_34f4ec[0] + (*(int *)(p + 696) << 2) + 136);
        if (*D_002412A0 >= 2)
            obj[98] = 1;
        if (*(int *)(p + 684) == 0)
            obj[190] = (obj[190] | 16) & ~8;
        else if (*(int *)(p + 684) == 1)
            obj[190] = (obj[190] | 8) & ~16;
        else
            obj[190] &= ~24;

        effectPulseChildrenForParent_Metropolis(obj, 0x109a);
        attachedMoby10aePulseChildrenForParent_Metropolis(obj, 0x109a);
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
