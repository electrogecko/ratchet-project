// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001DC278 D_001DC27C D_001DC280

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u8 pad[32];
    int color[4];
    u8 rest[144];
    int timer, duration;
    u8 *secondary;
    int unused;
    u8 *primary;
    u8 tail[12];
} Slot;
typedef struct { Slot slots[3]; float *settings; int count; } Link;
extern int D_001DC278, D_001DC27C;
extern float D_001DC280[9];
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);

u8 *effectMultiTargetLinkCreateOClass1be6_Metropolis(
    int count, u8 **targets, int type, int limit, int duration, float size)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1be6, 688);
    register int index __asm__("$17") = 0;

    if (obj) {
        Link *p = *(Link **)(obj + 104);
        int i, j;
        register int more __asm__("$2");

        *(u16 *)(obj + 50) = 255;
        obj[48] = 255;
        obj[32] = 0;
        p->settings = D_001DC280;
        p->settings[8] = size * .02f;
        p->settings[7] = size * .05f;
        p->count = limit < 4 ? limit : 3;

        /* Count only live targets. A completed pair advances the slot. */
        j = 0;
        i = 0;
        if (count > 0 && p->count > 0) do {
            u8 *target = targets[j];
            Slot *s;

            if (!target || target[32] == 254 || target[32] == 253 || (*(u16 *)(target + 52) & 2))
                goto next;
            s = &p->slots[index];
            if (!s->primary) {
                s->primary = target;
                switch (type) {
                case 1:
                    D_001DC278 = 0xff0086ff;
                    D_001DC27C = 0x200057ff;
                    break;
                case 4:
                    D_001DC278 = 0xffeb86c9;
                    D_001DC27C = 0x20ba008d;
                    break;
                case 5:
                    D_001DC278 = 0xffbedb6b;
                    D_001DC27C = 0x200057ff;
                    break;
                case 2:
                    D_001DC278 = 0xffd1c0ff;
                    D_001DC27C = 0x204500ff;
                    break;
                case 3:
                default:
                    D_001DC278 = 0xffe6925b;
                    D_001DC27C = 0x20a40032;
                    break;
                }
                s = &p->slots[index];
                s->color[1] = s->color[0] = D_001DC278;
                s->color[3] = s->color[2] = D_001DC27C;
            } else {
                s->secondary = target;
                s->timer = s->duration = duration;
                index++;
            }
            i++;
        next:
            j++;
            if (i >= count)
                break;
            more = index < p->count;
        } while (more);

        *(int *)(obj + 152) = 0;
        *(u16 *)(obj + 52) = (*(u16 *)(obj + 52) | 0x41) & ~0x1000;
        soundStopHandlesForOwner_Metropolis(obj, 1);
    }
    return obj;
}
