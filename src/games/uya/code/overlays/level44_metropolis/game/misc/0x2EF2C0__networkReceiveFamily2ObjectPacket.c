// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_002495F0;
extern int D_002495E4;
extern char *family2ObjectFindByUid_Metropolis(int);
extern void family2ObjectApplyOwnerMigrationPacket_Metropolis(void *);
extern void *family2ObjectAllocQueuedPacket_Metropolis(void *);
extern void func_11D380(void *, void *, int);
extern void family2ObjectRemovePendingCreatePacket_Metropolis(int);

int networkReceiveFamily2ObjectPacket_Metropolis(int a0, int a1, int a2, int *pkt)
{
    char *obj;
    int *hdr = pkt + 2;
    int uid = hdr[1];
    void *dst;
    D_002495F0++;
    obj = family2ObjectFindByUid_Metropolis(uid);
    dst = 0;
    if (pkt[2] == 6)
    {
        family2ObjectApplyOwnerMigrationPacket_Metropolis(pkt);
        return pkt[0];
    }
    if (obj != 0)
    {
        dst = family2ObjectAllocQueuedPacket_Metropolis(obj + 0x38);
    }
    else if (pkt[2] == 0 || pkt[2] == 3)
    {
        dst = family2ObjectAllocQueuedPacket_Metropolis(&D_002495E4);
    }
    if (dst != 0)
    {
        func_11D380(dst, pkt, pkt[0]);
    }
    else if (hdr[0] == 2 && obj == 0)
    {
        family2ObjectRemovePendingCreatePacket_Metropolis(hdr[1]);
    }
    return pkt[0];
}
