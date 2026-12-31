// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int family2ObjectFindDeferredCreateSlotByUid_Metropolis(int);
extern char *family2ObjectNextDeferredCreateSlotObject_Metropolis(int, int *);
extern void effect109dGroupCollectPathNodes_Metropolis(char *, int);

void effect109dPromoteNextSiblingOnRelease_Metropolis(char *moby)
{
    int uid = *(int *)(*(char **)(moby + 0x68) + 0x2AC);
    if (uid != 0xFF)
    {
        int slot = family2ObjectFindDeferredCreateSlotByUid_Metropolis(uid);
        int idx = 0;
        char *obj;
        while ((obj = family2ObjectNextDeferredCreateSlotObject_Metropolis(slot, &idx)) != 0)
        {
            char *other = *(char **)(obj + 0x1C);
            if (other == 0)
            {
                break;
            }
            if (other != moby && other != 0 && *(unsigned char *)(other + 0x20) != 0xFE && *(unsigned char *)(other + 0x20) != 0xFD)
            {
                *(int *)(*(char **)(other + 0x68) + 0x264) = 0x539;
                effect109dGroupCollectPathNodes_Metropolis(other, 1);
                return;
            }
            idx++;
        }
    }
}
