// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned short u16;

extern int *D_002412A0;
extern int family2ObjectIsLocalOwner_Metropolis(int *);
extern u8 *family2ObjectCreateOrReuseMoby_Metropolis(int, int, int, int, int);
extern void memFill32_Metropolis(void *, int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);
extern void mobyAttitudeSetControllerTuning_Metropolis(u8 *, float, float, float, float);

u8 *effect1a91CreateFromEvent_Metropolis(int owner, int unused, int *event)
{
    int *data = event + 2;
    int id = event[6];
    int local = family2ObjectIsLocalOwner_Metropolis(event);
    u8 *obj = family2ObjectCreateOrReuseMoby_Metropolis(0x1a91, data[1], event[1], local, id);

    if (obj) {
        u8 *p;
        float health, value;
        int target, limit, a, b, c;

        {
            register int flags __asm__("$3") = *(u16 *)(obj + 52);
            {
                int alpha = 127;
                __asm__ ("" : "+r"(alpha) : "r"(flags));
                obj[48] = alpha;
            }
            __asm__ volatile ("" : : "m"(obj[48]));
            {
                register int count __asm__("$4") = 127;
                *(u16 *)(obj + 50) = count;
            }
            __asm__ ("" : "+r"(flags) : "m"(*(u16 *)(obj + 50)));
            *(u16 *)(obj + 52) = flags | 32;
        }
        __asm__ volatile ("" : : : "memory");
        p = *(u8 **)(obj + 104);
        {
            register int *mode __asm__("$4") = D_002412A0;
            if (*mode >= 2)
                obj[98] = 1;
        }

        *(int *)(p + 688) = 0;
        obj[32] = 0;
        *(int *)(p + 676) = 0;

        /* Preserve the event settings across the partial state reset. */
        health = *(float *)(p + 692);
        target = *(int *)(p + 704);
        value = *(float *)(p + 696);
        limit = *(int *)(p + 1100);
        b = *(int *)(p + 1124);
        c = *(int *)(p + 1128);
        a = *(int *)(p + 1108);
        if (limit < 100)
            limit = 100;

        memFill32_Metropolis(p + 660, 0, 472);
        *(float *)(p + 692) = health;
        *(int *)(p + 704) = target;
        *(float *)(p + 696) = value;
        *(int *)(p + 1128) = c;
        *(int *)(p + 1124) = b;
        *(int *)(p + 1108) = a;
        *(int *)(p + 672) = 2;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
        mobyAttitudeSetControllerTuning_Metropolis(obj,
            0.00083333335f, 0.050000004f, 0.00174532935f, 0.104719765f);

        *(float *)(p + 432) = 1.3f;
        *(short *)(p + 52) = (int)*(float *)(p + 692);
        *(float *)(p + 428) = 2.5f;
        *(float *)(p + 424) = 1.0f;
        __asm__ ("" : "+r"(limit) :
            "m"(*(float *)(p + 432)), "m"(*(short *)(p + 52)),
            "m"(*(float *)(p + 428)), "m"(*(float *)(p + 424)));
        *(volatile int *)(p + 1100) = limit;
        *(volatile float *)(p + 48) = *(float *)(p + 692);
    }
    return obj;
}
