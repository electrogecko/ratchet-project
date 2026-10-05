/* shelf-compile-profile: opt_stack */

/* Guber Subsystem: Player Linked 0xCBE Control UI Offset Resolution
 *
 * Resolves team control slot from g_34f4ec (+0x88 / +0x8C matching player+0x2548),
 * indexes into moby pool (*(char**)0x002485DC + (idx << 8)), queries
 * oClass0cbeActivationCountPastLimit_Metropolis and oClass0cbeHasActivationLatch_Metropolis,
 * and computes the UI offset:
 *   Base: 90
 *   If latched: 210
 *   If pastLimit: +120
 *   If pastLimit && latched: +120
 */

int oClass0cbeActivationCountPastLimit_Metropolis(void *obj);
int oClass0cbeHasActivationLatch_Metropolis(void *obj);

int playerResolveLinked0cbeControlUiOffset_Metropolis(void *player)
{
    char *table = *(char **)0x0034F4EC;
    int playerId = *(int *)((char *)player + 0x2548);
    char *entry = 0;
    int offset = 90;
    int pastLimit;
    int hasLatch;

    if (*(int *)(table + 0x88) == playerId) {
        int idx = *(int *)(table + 0x40);
        entry = *(char **)0x002485DC + (idx << 8);
    } else if (*(int *)(table + 0x8C) == playerId) {
        int idx = *(int *)(table + 0x44);
        entry = *(char **)0x002485DC + (idx << 8);
    }

    if (!entry) {
        return offset;
    }

    pastLimit = oClass0cbeActivationCountPastLimit_Metropolis(entry);
    hasLatch = oClass0cbeHasActivationLatch_Metropolis(entry);

    if (hasLatch) offset = 210;
    if (pastLimit) offset += 120;
    if (pastLimit && hasLatch) offset += 120;

    return offset;
}
