// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct Manipulator {
    int pad[2];
    struct Manipulator *next;
    unsigned char reserved[52];
} Manipulator;

extern void memFill32_Metropolis(unsigned int *out, unsigned int value, int bytes);

void mobyDetachManipulator_Metropolis(unsigned char *moby, Manipulator *target)
{
    Manipulator *cur, *head;

    if (!target)
        return;

    head = *(Manipulator **)(moby + 84);
    if (head == target)
        *(Manipulator **)(moby + 84) = target->next;
    else if (head) {
        cur = head;
        while (cur->next && cur->next != target)
            cur = cur->next;
        if (cur->next == target)
            cur->next = target->next;
    }

    /* A non-null target is cleared even when it was not linked. */
    memFill32_Metropolis((unsigned int *)target, 0, 64);
}
