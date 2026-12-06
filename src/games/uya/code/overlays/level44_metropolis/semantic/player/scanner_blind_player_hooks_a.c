/* Scanner-blind player callback hooks (Task 13, semantic reconstruction -- not linked). */

/* playerVTableNoop_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerVTableNoop_Metropolis(void) { }

/* playerWeaponEffectLayerNoop_Metropolis  2 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerWeaponEffectLayerNoop_Metropolis(unsigned char *p) { (void)p; }

/* playerJumpBehaviorTailNoop_Metropolis  2 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerJumpBehaviorTailNoop_Metropolis(unsigned char *p) { (void)p; }

/* playerWalkPostTweakerRefreshNoop_Metropolis  2 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerWalkPostTweakerRefreshNoop_Metropolis(unsigned char *p) { (void)p; }

/* playerMovementBehaviorHookNoop_Metropolis  2 instructions
 * contract : (player, float, float) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerMovementBehaviorHookNoop_Metropolis(
    unsigned char *p, float a, float b)
{
    (void)p; (void)a; (void)b;
}

/* playerPostDamageProcessingHookNoop_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerPostDamageProcessingHookNoop_Metropolis(void *player) { (void)player; }

/* playerStateDispatchHookNoop_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerStateDispatchHookNoop_Metropolis(void) { }

/* playerPostStateDispatchNoop_Metropolis  2 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerPostStateDispatchNoop_Metropolis(unsigned char *p) { (void)p; }

/* playerLateUpdateNoop_Metropolis  2 instructions
 * contract : (player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void playerLateUpdateNoop_Metropolis(unsigned char *p) { (void)p; }
