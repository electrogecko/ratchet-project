// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    char data[196];
    void *effect;
} CameraEffectSlot;

extern char D_24A0A0[];
extern char *effectOClass03efCreate_Metropolis(float *, int);
extern void vaMobyDeleteFunc_Metropolis(void *);

void func_0043A3B0(int id, char *camera)
{
    unsigned offset = id * 0x460U;
    CameraEffectSlot *aux = (CameraEffectSlot *)(D_24A0A0 + offset);

    if (!*(short *)(camera + 134)) {
        if (!aux->effect)
            aux->effect = effectOClass03efCreate_Metropolis(
                (float *)((unsigned)D_24A0A0 - 96 + offset), id);
    } else if (aux->effect) {
        vaMobyDeleteFunc_Metropolis(aux->effect);
        aux->effect = 0;
    }
}
