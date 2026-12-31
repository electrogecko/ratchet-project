typedef unsigned char u8;
typedef unsigned short u16;
extern short *D_28EAA0[];
extern int D_00248618;
extern u8 *D_002485DC;
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern int vaCollMobysSphereFix_Metropolis(float *, int, int, int, float);
extern void teamControlResetNodeMobyState_Metropolis(u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void mobyAnimBlendToSequence_Metropolis(u8 *, int, int, int);

#define NODE_CHILD (*(u8 **)(p + 600))

void teamControlActivatePathNode_Metropolis(int group)
{
    short *node;

    if (group == 255)
        return;
    node = D_28EAA0[group];
    /* At entry node is the list head. On advancement the sign bit of the
     * previous entry marks the end of a packed group. */
    while ((u8)group != 255 && group <= D_00248618 && node &&
           (node[-1] >= 0 || node == D_28EAA0[group])) {
        u8 *obj = D_002485DC + ((*node & 0x7fff) << 8);
        u8 *p;

        if (!obj)
            break;

        p = *(u8 **)(obj + 104);
        *(u16 *)(obj + 52) |= 0x41;
        *(u16 *)(obj + 52) &= ~0x1000;
        *(int *)(obj + 152) = 0;
        soundStopHandlesForOwner_Metropolis(obj, 1);
        if (NODE_CHILD) {
            *(u16 *)(NODE_CHILD + 52) |= 0x41;
            *(u16 *)(NODE_CHILD + 52) &= ~0x1000;
            *(int *)(NODE_CHILD + 152) = 0;
            soundStopHandlesForOwner_Metropolis(NODE_CHILD, 1);
        }

        if (!vaCollMobysSphereFix_Metropolis((float *)(obj + 16), 1, 0, 0, 0.75f)) {
            teamControlResetNodeMobyState_Metropolis(obj);
            if (*(int *)(p + 560)) {
                mobySetStateAndRememberPrevious_Metropolis(obj, 3, -1);
            } else {
                if (obj[67])
                    mobyAnimBlendToSequence_Metropolis(obj, 0, 0, 1);
                *(float *)(obj + 72) = 1.0f;
                mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
            }
        } else {
            mobySetStateAndRememberPrevious_Metropolis(obj, 9, -1);
        }
        ++node;
    }
}

#undef NODE_CHILD
