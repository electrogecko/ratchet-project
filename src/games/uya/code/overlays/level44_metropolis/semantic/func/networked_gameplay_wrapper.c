/* Networked-gameplay wrapper moby update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern short D_1A6488;
extern int D_34F2E0;
extern int D_1A5FC0;
extern int D_1A6454;
extern int D_2407B0;

extern void matchStateInitSharedTables_Metropolis(
    int gameDataValue, void *baseTable, void *teamControlTable,
    void *scoreTable);
extern void vaUpdateNetworkedGameplaySystems_Metropolis(void);

/* networkedGameplayWrapperUpdate_Metropolis  42 instructions
 * contract : perform one-time match-table initialization on state zero, then
 *            delegate every later frame to the networked gameplay updater
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the derived game-data value stays -1 when the product is zero;
 *            the pre-init global invalidation runs on every call
 *
 * ## INITIALIZES THEN TICKS THE NETWORKED GAMEPLAY SYSTEMS
 */
void networkedGameplayWrapperUpdate_Metropolis(Moby *moby)
{
    if (D_1A6488 != 0)
        D_34F2E0 = -1;

    if (moby->state == 0) {
        unsigned char *pvars = (unsigned char *)moby->pVar;
        int multiplier;
        int count;
        int product;
        int gameDataValue = -1;

        if (D_1A5FC0 == 0) {
            multiplier = 300000;
            count = D_1A6454 & 7;
        } else {
            multiplier = 60000;
            count = D_2407B0;
        }
        product = count * multiplier;
        if (product != 0)
            gameDataValue = product;

        matchStateInitSharedTables_Metropolis(
            gameDataValue, pvars, pvars + 0x1b0, pvars + 0x200);
        moby->updateDist = (char)0xff;
        moby->state = 1;
    } else {
        vaUpdateNetworkedGameplaySystems_Metropolis();
    }
}
