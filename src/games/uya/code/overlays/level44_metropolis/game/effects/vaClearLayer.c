// shelf-compile-profile: g8_opt_stack_ps2eeas

extern int uiReleaseRefCountedObject_Metropolis(void *);
extern int uiGetGroupIndex_Metropolis(char *);
extern void *uiGetWidgetIdScanIterator_Metropolis(int);
extern int uiWidgetIdScanAdvanceRange_Metropolis(void *);

int vaClearLayer_Metropolis(void *group, int layer)
{
    if ((unsigned)layer < 35) {
        int i;
        register void **base __asm__("$3") = *(void ***)group;
        register unsigned offset __asm__("$2") = layer << 2;
        register void **slot __asm__("$16") = (void **)(offset + (unsigned)base);

        slot += 20;
        /* Materialize the slot address before releasing the current object. */
        __asm__ ("" : "+r"(slot));

        if (*slot)
            uiReleaseRefCountedObject_Metropolis(*slot);
        *slot = 0;

        for (i = 15; i >= 0; --i)
            uiWidgetIdScanAdvanceRange_Metropolis(
                uiGetWidgetIdScanIterator_Metropolis(uiGetGroupIndex_Metropolis(group)));
        return 1;
    }
    return 0;
}
