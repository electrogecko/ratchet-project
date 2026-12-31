typedef struct { // 0x2bc
    /* 0x000 */ int group;
    /* 0x004 */ int pad[3];
    /* 0x010 */ int indices[8];
    /* 0x030 */ int pad1[162];
    /* 0x2b8 */ int team;
} Path;

typedef struct { // 0x100
    /* 0x00 */ char pad[32];
    /* 0x20 */ unsigned char state;
    /* 0x21 */ unsigned char pad2[71];
    /* 0x68 */ Path *data;
    /* 0x6c */ char pad3[62];
    /* 0xaa */ short type;
    /* 0xac */ char pad4[84];
} Moby;

extern Moby *D_002485DC;
extern int D_00248618;
extern short *D_0028EAA0[];

Moby *effectPathFindInactiveChildByOClass_Metropolis(Moby *obj, int type)
{
    register Path *p __asm__("$11") = obj->data;
    Moby *fallback = 0;
    int i;

    if (p->group != -1) {
        short *slot = D_0028EAA0[p->group];
        register int group __asm__("$8") = p->group;
        Moby *child;

        goto check;
    load:
        {
            child = &D_002485DC[*slot & 0x7fff];
            if (!child)
                goto done;
            if (child->type == type && (child->state == 37 || child->state == 38)) {
                if (type != 0x109f) {
                found:
                    return child;
                }
                if (child->data->team == -1)
                    goto found;
                /* Keep the first assigned 0x109f child as a last resort. */
                if (!fallback)
                    fallback = child;
            }
            ++slot;
        check:
            /* The high bit closes a group. The preceding slot may close the prior group. */
            if ((group & 255) == 255 || group > D_00248618 || !slot ||
                (slot[-1] < 0 && slot != D_0028EAA0[group]))
                goto done;
            goto load;
        }
    }

done:
    {
        register int *next __asm__("$6") = p->indices;

        for (i = 0; i < 8; ++i, ++next) {
            __asm__ ("" : : "r"(next));
            if (*next != -1) {
                Moby *child = (Moby *)(((unsigned)*next << 8) + (unsigned)D_002485DC);
                if (child->type == type && (child->state == 37 || child->state == 38)) {
                    __asm__ ("" : : "r"(child));
                    return child;
                }
            }
        }
    }
    return type == 0x109f ? fallback : 0;
}
