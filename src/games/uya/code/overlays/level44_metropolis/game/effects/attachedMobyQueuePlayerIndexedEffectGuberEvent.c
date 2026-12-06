/* shelf-compile-profile: opt_stack */

/* Effects Subsystem: Attached Moby Player-Indexed Effect Guber Event Serialization
 *
 * Serializes and queues a player-indexed effect network event for an attached moby.
 * Allocates a Guber event with kind=playerIndex, unk=0, priority=-1 (0xFFFFFFFF).
 * Serializes payload:
 *   1. playerIndex (4 bytes)
 *   2. position/direction vector (16 bytes)
 *   3. effectParam float scalar (4 bytes)
 *   4. extra flag/integer (4 bytes)
 */

void *guberEventCreateForMoby_Metropolis(void *moby, int playerIndex, int unk, int priority);
void guberEventWriteBytes_Metropolis(void *event, const void *src, int size);

void attachedMobyQueuePlayerIndexedEffectGuberEvent_Metropolis(
    float effectParam, void *moby, int playerIndex,
    const void *position, int flag)
{
    int p1;
    float p2;
    int p3;
    void *event = guberEventCreateForMoby_Metropolis(moby, playerIndex, 0, -1);

    p1 = playerIndex;
    guberEventWriteBytes_Metropolis(event, &p1, 4);
    guberEventWriteBytes_Metropolis(event, position, 16);
    p2 = effectParam;
    guberEventWriteBytes_Metropolis(event, &p2, 4);
    p3 = flag;
    guberEventWriteBytes_Metropolis(event, &p3, 4);
}
