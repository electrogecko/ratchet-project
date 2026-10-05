/* shelf-compile-profile: opt_stack */

/* Multiplayer Match HUD:
 * Handles player color formatting and end-of-match UI actor status text.
 *
 * matchHudGetPackedPlayerColor_Metropolis:
 *   Retrieves RGB channels from interleaved color lookup tables (idx = playerIndex * 3),
 *   packing them into an ABGR 32-bit color word (0x80000000 | (b << 16) | (g << 8) | r).
 *
 * matchHudGetEndStateActorLabelString_Metropolis:
 *   Resolves the localized UI message string for the given match actor from table D_246488.
 */

extern unsigned char D_246449[];
extern unsigned char D_24644A[];
extern unsigned char D_1DABB8[8];
extern int D_246488[];

char *vaUiMsgStringFunc_Metropolis(int msgId);
unsigned int matchHudGetPackedPlayerColor_Metropolis(int playerIndex);
char *matchHudGetEndStateActorLabelString_Metropolis(int actorIndex);

unsigned int matchHudGetPackedPlayerColor_Metropolis(int playerIndex) {
    int idx = playerIndex * 3;
    unsigned int g = D_246449[idx];
    unsigned int b = D_24644A[idx];
    unsigned int r = D_1DABB8[idx];
    return (b << 16) | ((g << 8) | 0x80000000) | r;
}

char *matchHudGetEndStateActorLabelString_Metropolis(int actorIndex) {
    return vaUiMsgStringFunc_Metropolis(D_246488[actorIndex]);
}
