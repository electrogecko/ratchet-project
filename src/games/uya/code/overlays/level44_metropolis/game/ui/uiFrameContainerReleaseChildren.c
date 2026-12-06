/* shelf-compile-profile: opt_stack */

struct UiContainerFrame {
    void *children[18];
    int count;
};

struct UiFrameContainer {
    unsigned char pad[44];
    struct UiContainerFrame *frame;
};

extern void uiReleaseRefCountedObject_Metropolis(void *);

void uiFrameContainerReleaseChildren_Metropolis(struct UiFrameContainer *container)
{
    int i;

    for (i = 0; i < container->frame->count; i++)
    {
        void **slot = (void **)((i << 2) + (int)container->frame);

        if (*slot != 0)
        {
            uiReleaseRefCountedObject_Metropolis(*slot);
        }
        *slot = 0;
    }
}
