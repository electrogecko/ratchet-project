// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned short u16;

extern int *D_002412A0;
extern int *D_0034F4EC[];
extern int family2ObjectIsLocalOwner_Metropolis(int *);
extern u8 *family2ObjectCreateOrReuseMoby_Metropolis(int, int, int, int, int);
extern void memFill32_Metropolis(void *, int, int);
extern void effectActorSetColorFromSelector_Metropolis(u8 *, int);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int, int);
extern int randomIntMod_Metropolis(int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

static inline int actorSelector(int index)
{
    return *(int *)((u8 *)D_0034F4EC[0] + (index << 2) + 136);
}

u8 *effect109dCreateFromEvent_Metropolis(int owner, int unused, int *event)
{
    int *data = event + 2;
    int *args = event + 10;
    float *pos = (float *)(event + 6);
    int local = family2ObjectIsLocalOwner_Metropolis(event);
    u8 *obj = family2ObjectCreateOrReuseMoby_Metropolis(0x109d, data[1], event[1], local, args[6]);

    if (obj) {
        u8 *p;

        *(u16 *)(obj + 52) |= 32;
        memFill32_Metropolis(*(void **)(obj + 104), 0, 992);
        effectActorSetColorFromSelector_Metropolis(obj, -1);
        if (*D_002412A0 >= 2)
            obj[98] = 1;

        *(float *)(obj + 16) = pos[0];
        *(float *)(obj + 20) = pos[1];
        *(float *)(obj + 24) = pos[2];
        *(float *)(obj + 28) = pos[3];
        *(float *)(obj + 24) = collSampleRaisedPointLineHit_Metropolis((float *)(obj + 16), 0, 0, 0.5f);

        p = *(u8 **)(obj + 104);
        *(int *)(p + 680) = args[0];
        *(int *)(p + 684) = args[1];
        *(u8 **)(p + 28) = p + 112;
        *(u8 **)(p + 12) = p + 544;
        *(u8 **)(p + 0) = p + 48;
        *(u8 **)(p + 16) = p + 352;
        *(int *)(p + 612) = args[2];
        p[829] = ((u8 *)args)[12];
        *(int *)(p + 704) = args[4];

        if (p[829] == 1) {
            *(int *)(p + 696) = args[5];
            *(int *)(p + 780) = 0;
            *(int *)(p + 640) = 0;
            effectActorSetColorFromSelector_Metropolis(obj, *(int *)(p + 704));
        } else {
            if (*(int *)(p + 680) != -1)
                *(int *)(p + 704) = actorSelector(*(int *)(p + 680));
            *(int *)(p + 696) = -1;
            p[829] = 1;
            *(int *)(p + 708) = args[5];
            effectActorSetColorFromSelector_Metropolis(obj, *(int *)(p + 704));
        }
        if (*(int *)(p + 680) != -1)
            *(int *)(p + 704) = actorSelector(*(int *)(p + 680));
        if (*(int *)(p + 704) != -1)
            family2ObjectRegisterActiveActorTarget_Metropolis(owner, *(int *)(p + 704));
        if (randomIntMod_Metropolis(4000) > 3000)
            *(u16 *)(obj + 52) |= 0x8000;

        /* The 1337 case skips the config copy but still refreshes bounds. */
        if (*(int *)(p + 612) != 1337) {
            register u8 *config __asm__("$4") = *(u8 **)(obj + 36);
            register unsigned int flags __asm__("$3") = *(u16 *)(obj + 52) & ~0x41;

            *(u16 *)(obj + 52) = flags;
            *(u16 *)(obj + 52) = flags | (*(u16 *)(config + 68) & 0x1000);
            *(int *)(obj + 152) = *(int *)(config + 16);
        }
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
