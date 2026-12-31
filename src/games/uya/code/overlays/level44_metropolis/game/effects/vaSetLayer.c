// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

extern char *uiFindWidgetByIdInGroup_Metropolis(void *, int);
extern int uiReleaseRefCountedObject_Metropolis(void *);
extern void uiRetainRefCountedObject_Metropolis(int *);
extern int D_00245DF0;
typedef int (*WidgetTest)(char *, int);

int vaSetLayer_Metropolis(void *group, int layer, int value)
{
    if ((unsigned)layer < 35) {
        register unsigned index __asm__("$3") = (unsigned)layer << 2;
        unsigned offset = index;
        char **base = *(char ***)group;
        char *widget;
        char *selected;
        char **slot;

        /* Keep the byte offset across the lookup and widget test. */
        __asm__ ("" : "+r"(index));
        {
            register char **entry __asm__("$3") = (char **)(index + (unsigned)base);
            char *current = entry[20];

            if (current)
                return 0;
        }

        widget = uiFindWidgetByIdInGroup_Metropolis(group, value);
        if (widget && (*(WidgetTest **)(widget + 8))[4](widget, D_00245DF0))
            selected = widget;
        else
            selected = 0;
        if (!selected)
            return 0;

        /* The callbacks can replace the table or populate this slot. */
        slot = (char **)(offset + (unsigned)*(char ***)group);
        slot += 20;
        if (*slot)
            uiReleaseRefCountedObject_Metropolis(*slot);
        *slot = selected;
        uiRetainRefCountedObject_Metropolis((int *)selected);
        return 1;
    }
    return 0;
}
