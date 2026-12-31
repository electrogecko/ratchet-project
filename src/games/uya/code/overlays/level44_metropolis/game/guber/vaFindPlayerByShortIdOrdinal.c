// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

typedef struct { unsigned char pad[0xE0]; short ids[8]; } Session;
extern Session *D_002417C0;
extern void *D_2494A0[];

void *vaFindPlayerByShortIdOrdinal_Metropolis(int id, int ordinal)
{
    register Session *raw __asm__("$2") = D_002417C0;
    Session *session = raw;
    int slot;

    if (!raw)
        return 0;

    for (slot = 0; slot < 8; slot++) {
        if (session->ids[slot] == id) {
            if (!ordinal) {
                void **players = D_2494A0;
                /* Materialize the player table base before indexing. */
                __asm__ ("" : "+r"(players));
                return players[slot];
            }
            ordinal--;
        }
    }
    return 0;
}
