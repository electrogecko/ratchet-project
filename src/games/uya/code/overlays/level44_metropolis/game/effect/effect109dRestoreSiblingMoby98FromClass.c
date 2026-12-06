/* shelf-compile-profile: opt_stack */
extern int family2ObjectFindDeferredCreateSlotByUid_Metropolis(int uid);
extern void *family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *index);

void effect109dRestoreSiblingMoby98FromClass_Metropolis(void *moby)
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
            *(int *)(sibling + 0x0098) = *(int *)(*(unsigned char **)(sibling + 0x0024) + 0x10);
        }
        index = index + 1;
    }
}
