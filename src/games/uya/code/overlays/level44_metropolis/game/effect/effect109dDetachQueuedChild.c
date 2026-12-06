/* shelf-compile-profile: g8_opt_stack */
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    char pad0[0x10];
    s128 unk10;
    unsigned char unk20;
    char pad21[0x47];
    struct Sub68 *unk68;
} Child;
typedef struct Sub68 {
    char pad0[0x29C];
    int unk29C;
    char pad2A0[0x5C];
    int unk2FC;
    int unk300;
    int unk304;
    char pad308[8];
    Child *unk310[16];
    char pad350[4];
    int unk354;
    char pad358[8];
    s128 unk360;
} Sub68;
typedef struct {
    char pad0[0x68];
    struct {
        char pad0[0x2FC];
        int unk2FC;
        char pad300[4];
        int unk304;
        char pad308[8];
        Child *unk310[16];
    } *unk68;
} Moby;

void *vaFindPlayerByHandle_Metropolis(int);
void effect109dOwnerTargetListRemove_Metropolis(void *, int);

void effect109dDetachQueuedChild_Metropolis(Moby *a0) {
    int i;
    Sub68 *s3 = (Sub68 *)a0->unk68;
    vaFindPlayerByHandle_Metropolis(s3->unk304);
    for (i = 0; i < s3->unk2FC; i++) {
        Child *c = s3->unk310[i];
        Sub68 *s0 = c->unk68;
        effect109dOwnerTargetListRemove_Metropolis(c, s0->unk304);
        *(unsigned char *)((char *)s0 + 0x33D) = 1;
        s0->unk304 = 0;
        s0->unk29C = 0;
        s0->unk300 = 1;
        *(unsigned char *)((char *)s0 + 0x33C) = 0;
        s3->unk310[i]->unk20 = 1;
        s0->unk360 = s3->unk310[i]->unk10;
        s0->unk354 = 0;
    }
}
