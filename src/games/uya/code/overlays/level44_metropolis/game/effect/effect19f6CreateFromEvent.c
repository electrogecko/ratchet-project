// shelf-compile-profile: g8_opt_stack_fieldstores_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned short u16;
extern int *D_002412A0;
extern int family2ObjectIsLocalOwner_Metropolis(int *);
extern u8 *family2ObjectCreateOrReuseMoby_Metropolis(int, int, int, int, int);
extern void memFill32_Metropolis(void *, int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effect19f6CreateFromEvent_Metropolis(int unused, int arg, int *event)
{
    int value = event[6];
    register int local __asm__("$2") = family2ObjectIsLocalOwner_Metropolis(event);
    register int *data __asm__("$3") = event + 2;
    u8 *obj;
    register int id __asm__("$5");

    __asm__ ("" : "+r"(data));
    id = data[1];
    __asm__("" : "+r"(local));
    obj = family2ObjectCreateOrReuseMoby_Metropolis(6646, id, event[1], local, value);

    if (obj) {
        register int *count __asm__("$4");
        u8 *p;
        float a, b;
        int timer, flags;
        register int opacity __asm__("$2") = 127;
        register int range __asm__("$4");

        obj[48] = opacity;
        range = 127;
        *(u16 *)(obj + 50) = range;
        *(u16 *)(obj + 52) |= 32;
        p = *(u8 **)(obj + 104);
        count = D_002412A0;
        if (*count >= 2)
            obj[98] = 1;
        *(int *)(p + 448) = 0;
        obj[32] = 0;
        *(int *)(p + 436) = 0;
        a = *(float *)(p + 452);
        b = *(float *)(p + 456);
        timer = *(int *)(p + 460);
        flags = *(int *)(p + 464);

        /* Preserve event parameters across the state reset. */
        memFill32_Metropolis(p + 420, 0, 72);
        *(int *)(p + 464) = flags;
        *(float *)(p + 452) = a;
        *(float *)(p + 456) = b;
        *(int *)(p + 432) = 2;
        *(int *)(p + 460) = timer < 250 ? 250 : timer;
        *(float *)(p + 48) = a;
        *(short *)(p + 52) = (int)a;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
