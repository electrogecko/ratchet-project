#include "metropolis_match_setup.h"

extern int D_0024145C;
extern int playerStateEventBitIsSet_Metropolis(unsigned char *player, int event);
extern void playerQueueStateEventNotification_Metropolis(unsigned char *player, int event);
extern void playerQueueStateEventVariantNotification_Metropolis(unsigned char *player, int first, int second);

/* Queue at most one notification. Events 2 and 3 share a single check. */
void playerQueueRespawnStateEventNotifications_Metropolis(unsigned char *player)
{
    if (!playerStateEventBitIsSet_Metropolis(player, 0))
        playerQueueStateEventNotification_Metropolis(player, 0);
    else if (!playerStateEventBitIsSet_Metropolis(player, 2) && !playerStateEventBitIsSet_Metropolis(player, 3))
        playerQueueStateEventVariantNotification_Metropolis(player, 2, 3);
    else if (!playerStateEventBitIsSet_Metropolis(player, 1))
        playerQueueStateEventNotification_Metropolis(player, 1);
    else if (!playerStateEventBitIsSet_Metropolis(player, 4) && D_002417C0->flags[11])
        playerQueueStateEventNotification_Metropolis(player, 4);
    else if (D_0024145C % 10 < 6 && !playerStateEventBitIsSet_Metropolis(player, 5) && D_002417C0->mode != 2)
        playerQueueStateEventNotification_Metropolis(player, 5);
    else if (D_0024145C % 10 < 6 && !playerStateEventBitIsSet_Metropolis(player, 20) && D_002417C0->mode != 2)
        playerQueueStateEventNotification_Metropolis(player, 20);
}
