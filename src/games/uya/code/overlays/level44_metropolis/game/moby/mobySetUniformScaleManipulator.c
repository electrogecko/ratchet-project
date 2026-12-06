/* shelf-compile-profile: opt_stack_nosplit */

typedef struct {
    unsigned char pad0;
    unsigned char unk01;
    unsigned char pad1[0x1e];
    float unk20;
    float unk24;
    float unk28;
} Manip;

extern unsigned char D_00241473;
extern void mobyAttachManipulator_Metropolis(void);
extern void mobyDetachManipulator_Metropolis(int a0, Manip *a1);

void mobySetUniformScaleManipulator_Metropolis(int a0, int a1, Manip *a2, float f12) {
    if (D_00241473 != 0) {
        if (a2->unk01 == 0) {
            mobyAttachManipulator_Metropolis();
        }
        a2->unk20 = f12;
        a2->unk24 = f12;
        a2->unk28 = f12;
    } else if (a2->unk01 != 0) {
        mobyDetachManipulator_Metropolis(a0, a2);
    }
}
