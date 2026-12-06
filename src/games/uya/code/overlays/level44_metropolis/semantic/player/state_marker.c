/* Player state markers (Task 13, semantic reconstruction -- not linked).
 *
 * ## SOLVED: this is obfuscated storage, and the decoded value is the state
 *
 * Earlier passes reconstructed the reader and called it opaque, then found a third
 * call site and concluded the values were an enumeration. Both were steps toward
 * the right answer and neither was it.
 *
 * `vaSetPlayerStateFunc` contains the writer, and it makes the whole scheme plain:
 *
 *     K            = table word at ((markerAddress * salt) % 510) * 4
 *     buf[0..3]    = markerAddress ^ K
 *     buf[4..7]    = newState      ^ K
 *
 * and those eight bytes are scattered across 8 rows of 255 bytes at column
 * `marker + 1`. The reader gathers the same eight bytes and computes
 *
 *     w0 = buf[0..3] ^ markerAddress   ==  K
 *     w1 = buf[4..7] ^ w0              ==  newState
 *
 * The key cancels exactly. **The decoded value IS the player state id**, stored so
 * that it appears nowhere in memory as a plain value -- split across eight rows and
 * masked with a key derived from its own address.
 *
 * That retroactively confirms the reader reconstruction below: it recovers the
 * state and discards the key, which is why `w0` looked like a pointless
 * intermediate.
 *
 * ## What the constants are
 *
 * 0x14, 0x31 and 0x92 are not magic cookies. They are player state ids:
 *
 *   0x14  PLAYER_STATE_JUMP_ATTACK
 *   0x31  PLAYER_STATE_VEHICLE
 *   0x92  PLAYER_STATE_MAGIC_TELEPORT
 *
 * These names and values agree with the UYA PlayerState enum. Retail transition
 * call sites independently identify 0x14 and 0x31. The `requestedState < 145`
 * test at 0x005128ac is a dispatch split: lower states use the first jump table,
 * while state 145 and above continue through the extended-state body. It is not
 * a range check and does not reject 0x92.
 *
 * ## The marker byte is a column index, not a value
 *
 * It selects which of 255 columns a player's state occupies. `vaSetPlayerStateFunc`
 * allocates it on first use by incrementing a counter at table byte 0, and
 * thereafter swaps the player's column with the byte at table byte 1 on every state
 * change -- so a player's storage MOVES each time its state is written.
 *
 * The key words are read from the same 2041-byte buffer the columns live in, so
 * key material and stored data overlap and the keys mutate as states are written.
 * There is no separate key table.
 *
 * ## Why the field lives on a player
 *
 * `attachedMobyTargetIsEligible` resolves a moby to its guber object and checks
 * `family == 0` before touching +0x19e4. `vaGuberGetObjectByUID` dispatches family
 * 0 to `vaFindPlayerByHandle`. So guber family 0 objects are **players**, which is
 * why these far offsets are legal on something that would be out of bounds on a
 * 0x54-byte GuberMobyObject.
 *
 * That also places the player slot table: 0x2494a0 sits exactly 0x20 below the
 * object active-list heads at 0x2494c0, continuing the tiling of 8-entry arrays.
 */

/* 0x3b6fe0. Not a lookup table -- a 2041-byte obfuscated store:
 *
 *   [0]              last allocated column, incremented before assignment
 *   [1]              swap slot; a player's column is exchanged with it on write
 *   [1 + row*255]    row `row` of 8, indexed by column
 *
 * Key words are read from this same buffer, so keys and data overlap. */
extern unsigned char g_playerStateStore[];   /* 0x3b6fe0 */

/* Multiplier folded into the key index. Read from 0x248048 at each write. */
extern unsigned int g_playerStateSalt;       /* 0x248048 */

/* playerDecodeStateMarker
 *
 * The routine is always inlined in retail, so it has no symbol of its own and no
 * instruction count to compare against. Pulled out here because it appears
 * verbatim at five call sites across three clusters and reconstructing it once is
 * the only way to make those call sites readable.
 *
 * confidence: the shape is certain -- every instruction accounted for at every
 *             call site, and all five agree
 * risks     : none
 *
 * A zero marker byte short-circuits to 0 without touching the table. Otherwise
 * eight bytes are gathered at stride 255, indexed by `(start + 5*i) & 7` -- five
 * being coprime with eight, so all rows are visited in a fixed permutation -- then
 * read back as two words and folded with the marker's ADDRESS.
 *
 * The address folded in here is the same address the writer folded in, so it
 * cancels regardless of where the player was allocated. That removes the concern
 * an earlier draft raised about runtime addresses defeating agreement between
 * peers: the scheme is address-bound but address-independent in its result.
 */
int playerDecodeStateMarker_Metropolis(unsigned char *marker)
{
    unsigned char code = *marker;
    unsigned char buf[8];
    unsigned int w0, w1;
    int start, i;

    if (code == 0) {
        return 0;
    }

    start = (int)(((unsigned int)marker - code) & 7);
    for (i = 0; i < 8; i++) {
        int row = (start + 5 * i) & 7;

        buf[i] = g_playerStateStore[code + 1 + row * 255];
    }

    w0 = ((unsigned int *)buf)[0] ^ (unsigned int)marker;
    w1 = ((unsigned int *)buf)[1] ^ w0;

    return (int)w1;
}

#define PLAYER_MARKER_A 0x19E4
#define PLAYER_MARKER_B 0x19E6

enum PlayerStateIds {
    PLAYER_STATE_JUMP_ATTACK = 0x14,
    PLAYER_STATE_VEHICLE = 0x31,
    PLAYER_STATE_MAGIC_TELEPORT = 0x92
};

extern int ammoPickupHasQueuedPickupEvent_Metropolis(void *pickup);

/* ammoPickupCanBeCollectedByPlayer  ~70 instructions with both decoders inlined
 * contract : (void *player, void *pickup) -> int, 1 when collectable
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks     : none
 *
 * Three independent reasons to refuse, checked in order:
 *
 *   1. the pickup already has a queued pickup event -- someone else got there
 *      first, and the event has not been applied yet
 *   2. state is VEHICLE, but ONLY when player +0x2530 is non-null and that
 *      object's +0x27b is set
 *   3. secondary state is JUMP_ATTACK
 *
 * The gate on step 2 is the interesting part. The state test is not consulted at
 * all unless a linked object exists and has a byte set. Both +0x2530 and its
 * +0x27b are unread elsewhere in what has been reconstructed.
 *
 * Written with the decoder called rather than inlined. Retail inlines it twice,
 * which is most of the function's length and none of its meaning.
 */
int ammoPickupCanBeCollectedByPlayer_Metropolis(void *player, void *pickup)
{
    unsigned char *p = (unsigned char *)player;
    void *linked;
    int blocked = 0;

    if (ammoPickupHasQueuedPickupEvent_Metropolis(pickup)) {
        return 0;
    }

    linked = *(void **)(p + 0x2530);
    if (linked != 0 && *((unsigned char *)linked + 0x27B) != 0) {
        if (playerDecodeStateMarker_Metropolis(p + PLAYER_MARKER_A) == PLAYER_STATE_VEHICLE) {
            blocked = 1;
        }
    }
    if (blocked) {
        return 0;
    }

    return playerDecodeStateMarker_Metropolis(p + PLAYER_MARKER_B) != PLAYER_STATE_JUMP_ATTACK;
}

/* playerAllocateStateColumn
 *
 * The column-assignment half of vaSetPlayerStateFunc, split out because it is a
 * distinct step and because it is the part with an observable side effect on
 * other players' storage.
 *
 * confidence: high -- every instruction accounted for
 * risks    : none
 *
 * First write for a player increments the counter at store byte 0 and assigns the
 * incremented value. Every later write SWAPS the player's column with the byte held
 * in store byte 1, so a player's storage relocates on each state change and the
 * displaced column is handed to whoever writes next.
 *
 * The counter is a single byte, so it wraps after 255 allocations and columns are
 * reused. Nothing here reclaims a column when a player leaves.
 */
static unsigned char playerAllocateStateColumn(unsigned char *marker)
{
    if (*marker == 0) {
        unsigned char fresh = (unsigned char)(g_playerStateStore[0] + 1);

        g_playerStateStore[0] = fresh;
        *marker = fresh;
    } else {
        unsigned char previous = *marker;

        *marker = g_playerStateStore[1];
        g_playerStateStore[1] = previous;
    }
    return *marker;
}

/* playerEncodeStateMarker
 *
 * The writer half. Inlined in retail like its reader, and the exact inverse of
 * playerDecodeStateMarker above.
 *
 * contract : (unsigned char *marker, int state) -> void
 * confidence: high
 * risks    : none
 *
 * The key K is read as a 32-bit word from the store at
 * ((markerAddress * salt) % 510) * 4, and both halves are masked with it. Since
 * the reader recomputes K by XOR-ing the address back out, the two only agree if
 * the address is unchanged between write and read -- which is why a player
 * structure must not be relocated while it holds state.
 */
void playerEncodeStateMarker_Metropolis(unsigned char *marker, int state)
{
    unsigned char column = playerAllocateStateColumn(marker);
    unsigned int key;
    unsigned char buf[8];
    int start, i;

    key = ((unsigned int *)g_playerStateStore)
              [((unsigned int)marker * g_playerStateSalt) % 510];

    ((unsigned int *)buf)[0] = (unsigned int)marker ^ key;
    ((unsigned int *)buf)[1] = (unsigned int)state ^ key;

    start = (int)(((unsigned int)marker - column) & 7);
    for (i = 0; i < 8; i++) {
        int row = (start + 5 * i) & 7;

        g_playerStateStore[column + 1 + row * 255] = buf[i];
    }
}
