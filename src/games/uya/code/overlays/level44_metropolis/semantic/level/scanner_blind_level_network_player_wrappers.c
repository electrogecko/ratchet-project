/* Scanner-blind level/network/player wrappers (Task 13, semantic reconstruction -- not linked). */

extern void levelStreamQueueInit_Metropolis(void *queue);
extern int guberEventReceiveRemote_Metropolis(
    int unused0, int unused1, int senderPeer, const void *packet);
extern void playerRequestDeath_Metropolis(unsigned char *player, int silent);

/* levelStreamQueueInitWrapper_Metropolis  7 instructions
 * contract : (queue) -> initialize stream queue
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelStreamQueueInitWrapper_Metropolis(void *queue)
{
    levelStreamQueueInit_Metropolis(queue);
}

/* networkReceiveGuberEventPacket_Metropolis  7 instructions
 * contract : forwards packet receiver arguments and consumed-byte return
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int networkReceiveGuberEventPacket_Metropolis(
    int unused0, int unused1, int senderPeer, const void *packet)
{
    return guberEventReceiveRemote_Metropolis(
        unused0, unused1, senderPeer, packet);
}

/* playerRequestDeathDefault_Metropolis  7 instructions
 * contract : (player) -> request non-silent/default death
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerRequestDeathDefault_Metropolis(unsigned char *player)
{
    playerRequestDeath_Metropolis(player, 0);
}
