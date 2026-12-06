/* shelf-compile-profile: opt_stack */
extern float vecDot3_Metropolis(const float *a, const float *b);
extern int family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);
extern void *family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *index);

void effect109dClearSiblingMoby98IfVectorActive_Metropolis(void *moby)
{
    unsigned char *pvar = *(unsigned char **)((unsigned char *)moby + 0x0068);
    int slot = family2ObjectFindDeferredCreateSlotByUid_Metropolis(
        *(int *)(pvar + 0x02AC));
    int index = 0;
    void *entry;

    while ((entry = family2ObjectNextDeferredCreateSlotObject_Metropolis(slot, &index)) != 0) {
        unsigned char *sibling = *(unsigned char **)((unsigned char *)entry + 0x1C);

        if (sibling == 0) {
            break;
        }
        if (sibling != (unsigned char *)moby) {
            unsigned char *siblingPvar = *(unsigned char **)(sibling + 0x0068);
            float dot = vecDot3_Metropolis((const float *)(pvar + 0x0110),
                                           (const float *)(siblingPvar + 0x0110));
            if (0.0f < dot) {
                *(void **)(sibling + 0x0098) = 0;
            }
        }
        index = index + 1;
    }
}
