/* Vehicle-child pending seat/death event maintenance
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct VehicleChild VehicleChild;

extern void *guberEventFindQueued_Metropolis(
    const void *object, int eventId, int requirePending);                       /* 0x5263d0 */
extern void *vaGuberEventCreate_Metropolis(
    void *object, int eventId, int delay, int route);                           /* 0x526300 */
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *src, int bytes);                                   /* 0x5267f8 */
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);             /* 0x4dfbe8 */

extern int *g_activePlayerCount;                       /* pointer at 0x2412a0 */
extern unsigned char *vaPlayerStructArray_Metropolis[]; /* 0x2494a0 */
extern int vehicleChildPoolCount_Metropolis;           /* 0x246378 */
extern unsigned char vehicleChildPool_Metropolis[];    /* 0x333ec0 */
extern int g_vehicleEventRecipientOrRoute;             /* 0x1a5fbc */

#define VEHICLE_CHILD_STRIDE             0x0340
#define VEHICLE_CHILD_OWNER              0x02D0
#define VEHICLE_CHILD_HEALTH             0x0308
#define VEHICLE_CHILD_EVENT_AGE          0x0330
#define VEHICLE_CHILD_DEATH_PENDING      0x0324

#define PLAYER_HANDLE                    0x0000
#define PLAYER_IS_LOCAL                  0x1A14
#define PLAYER_PENDING_VEHICLE_CHILD     0x252C
#define PLAYER_VEHICLE_REQUEST_STATE     0x254C

#define MOBY_SUBSTATE                    0x00BC
#define GUBER_EVENT_RECIPIENT_OR_ROUTE   0x0050

/* vehicleChildQueueGuberEvent  184 bytes / 46 instructions
 * contract : (VehicleChild *child, int payloadWord, int eventId,
 *             int recipientOrRoute) -> void
 * confidence: high
 * matchable: likely
 * risks    : event `+0x50` is called recipient/route because callers supply both shapes
 *
 * ## DEATH EVENTS SHARE ONE CHILD-SIDE SUPPRESSION LATCH
 *
 * Event ids are truncated to 16 bits. IDs six and fourteen both test child `+0x324`; an already
 * set latch returns before even searching the queue, while the first request sets it before the
 * search. Other ids neither inspect nor change the latch.
 *
 * An existing queued event is left completely untouched. Only a new event receives the four-byte
 * payload and route word, and only new creation clears child age `+0x330`.
 */
void vehicleChildQueueGuberEvent_Metropolis(
    VehicleChild *childPtr, int payloadWord, int eventId, int recipientOrRoute)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned int lowEventId = (unsigned int)eventId & 0xFFFF;
    unsigned char *event;

    if (lowEventId == 6 || lowEventId == 14) {
        if (*(int *)(child + VEHICLE_CHILD_DEATH_PENDING) != 0)
            return;
        *(int *)(child + VEHICLE_CHILD_DEATH_PENDING) = 1;
    }

    event = (unsigned char *)guberEventFindQueued_Metropolis(
        child, (int)lowEventId, 0);
    if (event == 0) {
        event = (unsigned char *)vaGuberEventCreate_Metropolis(
            child, (int)lowEventId, 0, -1);
        guberEventWriteBytes_Metropolis(event, &payloadWord, 4);
        *(int *)(event + GUBER_EVENT_RECIPIENT_OR_ROUTE) = recipientOrRoute;
        *(int *)(child + VEHICLE_CHILD_EVENT_AGE) = 0;
    }
}

/* vehicleChildClearPendingSeatRequests  148 bytes / 37 instructions
 * contract : (int seatRequestState, int childHandle) -> void
 * confidence: high
 * matchable: likely
 * risks    : request-state meanings one through four are established only by paired callers
 *
 * The player pointer is derived from the fixed 0x4500-stride player table, not the pointer array.
 * Matching requires all three conditions: request state, nonnull pending child, and that child's
 * handle. Retail clears only state `+0x254c`; it deliberately leaves the pending pointer intact.
 * The indirect active-player count is reloaded after every visited slot.
 */
void vehicleChildClearPendingSeatRequests_Metropolis(
    int seatRequestState, int childHandle)
{
    int i;

    for (i = 0; i < *g_activePlayerCount; ++i) {
        unsigned char *player = vaGetMissionDef_Metropolis(i);
        unsigned char *pendingChild;

        if (*(int *)(player + PLAYER_VEHICLE_REQUEST_STATE) != seatRequestState)
            continue;
        pendingChild = *(unsigned char **)(player + PLAYER_PENDING_VEHICLE_CHILD);
        if (pendingChild != 0 && *(int *)pendingChild == childHandle)
            *(int *)(player + PLAYER_VEHICLE_REQUEST_STATE) = 0;
    }
}

/* vehicleChildQueuePendingSeatAndDeathEvents  452 bytes / 113 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: unlikely -- branch-likely count reloads and the state switch are hand-shaped
 * risks    : owner substate exclusions are numeric because their gameplay names are unresolved
 *
 * ## ONLY REQUEST STATES TWO AND THREE QUEUE EVENT ONE
 *
 * Local players in states two or three queue event one against pending child `+0x252c`, carrying
 * the player's handle. States zero, one, four, and every value above four do nothing. If the
 * selected pending pointer is null, only the request state is cleared.
 *
 * ## THE DEATH SWEEP FORCES THE SUPPRESSION LATCH OPEN
 *
 * Every child with an owner, nonpositive health, and owner substate outside 7, 9, 10, and 11 has
 * `+0x324` cleared immediately before queueing event six. The queue helper sets it back to one;
 * an already queued event remains unchanged. Both loops reload their mutable count each pass.
 */
void vehicleChildQueuePendingSeatAndDeathEvents_Metropolis(void)
{
    int i;

    for (i = 0; i < *g_activePlayerCount; ++i) {
        unsigned char *player = vaPlayerStructArray_Metropolis[i];
        int requestState;

        if (player == 0 || player[PLAYER_IS_LOCAL] == 0)
            continue;
        requestState = *(int *)(player + PLAYER_VEHICLE_REQUEST_STATE);
        if (requestState == 2 || requestState == 3) {
            unsigned char *child =
                *(unsigned char **)(player + PLAYER_PENDING_VEHICLE_CHILD);
            if (child == 0) {
                *(int *)(player + PLAYER_VEHICLE_REQUEST_STATE) = 0;
            } else {
                vehicleChildQueueGuberEvent_Metropolis(
                    (VehicleChild *)child, *(int *)(player + PLAYER_HANDLE),
                    1, g_vehicleEventRecipientOrRoute);
            }
        }
    }

    for (i = 0; i < vehicleChildPoolCount_Metropolis; ++i) {
        unsigned char *child =
            vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;
        unsigned char *owner;
        unsigned char substate;

        if (child == 0)
            continue;
        owner = *(unsigned char **)(child + VEHICLE_CHILD_OWNER);
        if (owner == 0 || *(float *)(child + VEHICLE_CHILD_HEALTH) > 0.0f)
            continue;
        substate = owner[MOBY_SUBSTATE];
        if (substate == 7 || substate == 9 || substate == 11 || substate == 10)
            continue;
        *(int *)(child + VEHICLE_CHILD_DEATH_PENDING) = 0;
        vehicleChildQueueGuberEvent_Metropolis(
            (VehicleChild *)child, -1, 6, g_vehicleEventRecipientOrRoute);
    }
}
