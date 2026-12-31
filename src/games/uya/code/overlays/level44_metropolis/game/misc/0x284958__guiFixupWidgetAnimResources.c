// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct AnimEntry { int id; unsigned int ptr; };
struct WidgetHeader { char pad0[0x18]; int count; struct AnimEntry entries[1]; };
extern char D_00245420[];
extern char D_00245460[];
extern char D_00245490[];
extern int D_00242BDC;
extern void func_128BF0(char *, ...);
extern void guiFixupAnimResourcePointers_Metropolis(unsigned int);

void guiFixupWidgetAnimResources_Metropolis(struct WidgetHeader *hdr)
{
    struct AnimEntry *e;
    int count;
    int i;
    func_128BF0(D_00245420);
    e = hdr->entries;
    count = hdr->count;
    func_128BF0(D_00245460, e, count);
    for (i = 0; i < count; i++)
    {
        e->ptr += (unsigned int)hdr;
        guiFixupAnimResourcePointers_Metropolis(e->ptr);
        e++;
        D_00242BDC++;
    }
    func_128BF0(D_00245490);
}
