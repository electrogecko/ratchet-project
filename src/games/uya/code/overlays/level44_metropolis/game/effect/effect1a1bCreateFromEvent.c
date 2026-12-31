// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { float x, y, z; } Point;

extern void effect1a1bUpdate_Metropolis(void);
extern void effect1a1bDeferredTargetSearch_Metropolis(void);
extern u8 *effect1a1bCreateFromEvent_Metropolis(int, int, int *);
extern void effectActorRegisterOClassCallbacks_Metropolis(int, void *, void *, void *);
extern int *D_002412A0;
extern int family2ObjectIsLocalOwner_Metropolis(int *);
extern u8 *family2ObjectCreateOrReuseMoby_Metropolis(int, int, int, int, int);
extern void memFill32_Metropolis(void *, int, int);
extern void effectPulseChildrenForParent_Metropolis(u8 *, int);
extern void attachedMoby10aePulseChildrenForParent_Metropolis(u8 *, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effect1a1bCreateFromEvent_Metropolis(int unused, int arg, int *event)
{
    int value = event[6];
    register int local __asm__("$2") = family2ObjectIsLocalOwner_Metropolis(event);
    register int *data __asm__("$3") = event + 2;
    u8 *obj;
    register int owner __asm__("$6") = event[1];
    register int id __asm__("$5");

    __asm__ ("" : "+r"(data));
    id = data[1];
    __asm__ ("" : "+r"(local));
    obj = family2ObjectCreateOrReuseMoby_Metropolis(0x1a1b, id, owner, local, value);

    if (obj) {
        register u8 *other __asm__("$4");
        u8 *config;
        u8 *p;
        register int *count __asm__("$4");
        register int range __asm__("$6");
        int saved;
        register int opacity __asm__("$5") = 127;

        other = *(u8 **)(obj + 36);
        *(u16 *)(obj + 52) &= ~0x41;
        *(u16 *)(obj + 52) |= *(u16 *)(other + 68) & 0x1000;
        *(int *)(obj + 152) = *(int *)(other + 16);
        *(Point *)(obj + 16) = *(Point *)(event + 7);
        obj[48] = opacity;
        range = 127;
        {
            register int flags __asm__("$3");
            flags = *(u16 *)(obj + 52);
            count = D_002412A0;
            *(u16 *)(obj + 50) = range;
            *(u16 *)(obj + 52) = flags | 32;
            p = *(u8 **)(obj + 104);
        }
        if (*count >= 2)
            obj[98] = 1;

        config = *(u8 **)(obj + 36);
        *(u16 *)(obj + 52) &= ~0x41;
        *(u16 *)(obj + 52) |= *(u16 *)(config + 68) & 0x1000;
        *(int *)(obj + 152) = *(int *)(config + 16);
        obj[32] = 0;
        *(int *)(p + 676) = 0;

        saved = *(int *)(p + 684);
        memFill32_Metropolis(p + 496, 0, 268);
        {
            register int kind __asm__("$2") = 2;
            __asm__("" : "+r"(kind));
            {
                register int cls __asm__("$4") = 0x1a1b;
                register void *fn __asm__("$5") = effect1a1bUpdate_Metropolis;
                register void *search __asm__("$6") = effect1a1bDeferredTargetSearch_Metropolis;
                register void *create __asm__("$7") = effect1a1bCreateFromEvent_Metropolis;
                /* Keep the state store in the registration call delay slot. */
                __asm__("" : "+r"(cls) : "r"(kind), "r"(search), "r"(create), "r"(fn) : "memory");
                *(int *)(p + 672) = kind;
                effectActorRegisterOClassCallbacks_Metropolis(cls, fn, search, create);
            }
        }
        *(int *)(p + 684) = saved;
        p[62] = 1;
        effectPulseChildrenForParent_Metropolis(obj, 0x1a1b);
        attachedMoby10aePulseChildrenForParent_Metropolis(obj, 0x1a1b);
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
