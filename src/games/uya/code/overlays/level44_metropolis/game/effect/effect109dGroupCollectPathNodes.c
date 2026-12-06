/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    char pad0[0x70];
    int unk70[16];
} PVar1;

typedef struct {
    char pad0[0x68];
    PVar1 *unk68;
} Moby1;

typedef struct {
    char pad0[0x2AC];
    int unk2AC;
    char pad2B0[0x2FC - 0x2B0];
    int unk2FC;
    char pad300[0x10];
    void *unk310[16];
} PVar0;

typedef struct {
    char pad0[0x68];
    PVar0 *unk68;
} Moby0;

typedef struct {
    char pad0[0x90];
    int *unk90;
} NodeObj;

typedef struct {
    char pad0[0x1C];
    NodeObj *unk1C;
} SlotObj;

Moby1 *effectFindNearestOClass166f_Metropolis(void);
void *family2ObjectFindDeferredCreateSlotByUid_Metropolis(int);
SlotObj *family2ObjectNextDeferredCreateSlotObject_Metropolis(void *, int *);

void effect109dGroupCollectPathNodes_Metropolis(Moby0 *a0, int a1) {
    PVar0 *s0 = a0->unk68;
    Moby1 *s1;
    void *s3;
    int sp0;
    int s2 = 0;
    SlotObj *v0;
    s0->unk2FC = 0;
    s1 = effectFindNearestOClass166f_Metropolis();
    s3 = family2ObjectFindDeferredCreateSlotByUid_Metropolis(s0->unk2AC);
    sp0 = 0;
    while ((v0 = family2ObjectNextDeferredCreateSlotObject_Metropolis(s3, &sp0)) != 0) {
        NodeObj *n = v0->unk1C;
        if (n == 0) {
            break;
        }
        s0->unk310[s0->unk2FC] = n;
        if (s1 != 0 && a1 == 0) {
            s1->unk68->unk70[s2++] = *n->unk90;
        }
        s0->unk2FC++;
        sp0++;
    }
}
