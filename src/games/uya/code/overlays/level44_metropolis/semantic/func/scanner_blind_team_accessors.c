/* Scanner-blind player/vehicle team accessors (Task 13, semantic reconstruction -- not linked). */

#define SB_I32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))

/* playerFriendlyToTeam_Metropolis  4 instructions
 * contract : (player, team) -> player team equals team
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player is trusted as in retail
 */
int playerFriendlyToTeam_Metropolis(void *player, int team)
{
    return SB_I32(player, 0x2548) == team;
}

/* vehicleFriendlyToTeam_Metropolis  4 instructions
 * contract : (vehicle, team) -> vehicle team equals team
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vehicle is trusted as in retail
 */
int vehicleFriendlyToTeam_Metropolis(void *vehicle, int team)
{
    return SB_I32(vehicle, 0x32C) == team;
}
