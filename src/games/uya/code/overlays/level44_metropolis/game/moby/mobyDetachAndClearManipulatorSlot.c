// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

struct Moby;

typedef struct Link {
    int pad[7];
    struct Link *next;
    int rest[8];
} Link;

extern void memFill32_Metropolis(unsigned int *out, unsigned int value, int bytes);

void mobyDetachAndClearManipulatorSlot_Metropolis(struct Moby *owner, void **slot)
{
    Link **head = (Link **)((unsigned char *)owner + 0x50);
    register Link *target __asm__("$2") = *slot;
    register Link *cur __asm__("$3");

    if (!target)
        return;

    /* Retail assumes a nonempty owner list for an occupied slot. */
    cur = *head;
    if (cur == target) {
        target = target->next;
        *head = target;
    } else {
        register Link *match __asm__("$4") = target;

        __asm__ ("" : "+r"(match));
        if (cur->next) {
            Link *key = match;

            if (cur->next != match) {
                do {
                    cur = cur->next;
                } while (cur->next && cur->next != key);
            }
        }
        if (cur->next == match)
            cur->next = match->next;
    }

    /* The slot is cleared even when the target was not linked. */
    memFill32_Metropolis((unsigned int *)*slot, 0, sizeof(Link));
    *slot = 0;
}
