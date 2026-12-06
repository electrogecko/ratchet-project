/* Player damage attribution and weapon-event queue insertion (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaGetFilteredDamagerGuberObject_Metropolis(void *src);
extern void *vaGuberGetObjectByMoby_Metropolis(void *moby);
extern int playerHasWeaponUpgradeBit_Metropolis(void *owner, int weaponId);
extern int netBroadcastPlayerEvent_base(unsigned int flags, void *conn, int dest,
                                        void *ctx, int bytes, const void *payload);

extern unsigned char g_netSession[];    /* 0x1a5e50 */
extern unsigned char g_weaponClasses[]; /* 0x3ba090, 128-byte entries */
extern void *g_netEventContext;         /* 0x240760 */

#define P_HIT_CAUSE   0x24D0   /* int, the attribution code */
#define P_HIT_ID      0x24CC   /* int, the attributed guber id */
#define P_HIT_FILTER  0x2548   /* passed to the guber predicate */

#define P_EVT_COUNT   0x0360   /* byte */
#define P_EVT_SLOTS   0x0040   /* 10 x 80 bytes, ending exactly at P_EVT_COUNT */
#define P_EVT_HEAD    0x0364   /* sorted list head */
#define P_EVT_OWNER   0x0368
#define EVT_SLOT_FREE 255

#define SESSION_CLOCK    296
#define SESSION_SUPPRESS 368
#define SESSION_FLAGS    2004

/* playerWhoHitMe  224 instructions
 * contract : (unsigned char *p, void *source, int recordOnReject) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the >= 6877 arm (see below) has no expressible source form
 *
 * Decides who to credit for a hit, writing an attribution code to `+0x24d0` and a
 * guber id to `+0x24cc`. Returns 1 when attribution succeeded.
 *
 * ## Two different oClass tables, not one
 *
 * The direct path (the source resolves to a guber object) and the parent-walk path
 * both switch on `source->+0xaa`, but they are **separate tables with different
 * mappings**:
 *
 * | oClass | direct | parent-walk |
 * |---|---|---|
 * | 4231 | 2 | 2 |
 * | 4233 | -- | 4 |
 * | 4234 | -- | 5 |
 * | 4236 | 4 | -- |
 * | 4239 | 5 | 5, then a second lookup |
 * | 4244 | -- | 1 |
 * | 4245 | 1 | -- |
 * | 4246 | 3 | 3 |
 * | 4247 | 3 | -- |
 * | 4248 | -- | 6 |
 * | 4249 | 6 | -- |
 * | 4260 | 7 | 7 |
 * | 6315 | 10 | 10 |
 *
 * Every code appears in both tables but attached to a *different* oClass in five of
 * thirteen rows. Reconstructing one table and reusing it would misattribute exactly
 * the cases that distinguish a direct hit from one inherited through a parent.
 *
 * Note 4246 and 4247 share code 3 in the direct table because that arm is a **range**
 * (`>= 4246 && < 4248`), not two equality tests.
 *
 * ## Code 8 and 9 do not exist
 *
 * The codes run 1,2,3,4,5,6,7,10. Two gaps, in both tables. So the enumeration is
 * shared with something outside this function and two of its members are unreachable
 * from here.
 *
 * ## The `>= 6877` arm computes two comparisons and reads neither
 *
 * `slti $2,$3,7423` and `slti $2,$3,7799` land in delay slots whose results are
 * immediately overwritten, and all five exits in that arm go to the same place. So
 * every oClass at or above 6877 takes the default -- but the original had cases at
 * 7423, 7769, 7770, 7799 and 7801 with **empty bodies**, which is why the boundaries
 * survive as dead `slti`s.
 *
 * There is no C spelling that reproduces a dead comparison in a delay slot, so this
 * is the one part of the function a matching attempt has to reach through the switch
 * structure rather than through the source text.
 *
 * ## The parent walk stops on a self-referential parent
 *
 * `while (src->+0xb8 && src->+0xb8 != src)`. A node whose parent is itself terminates
 * the walk rather than looping -- the loop guard is the cycle check.
 *
 * ## The third argument only matters on rejection
 *
 * When the guber predicate accepts (meaning: the hit does *not* count), the function
 * returns 0 either way; `recordOnReject` decides whether `+0x24cc` is still stamped
 * with the id first. So the flag never changes the return value, only the trace it
 * leaves -- and a caller passing 0 gets a silent rejection.
 *
 * ## The predicate's sense is inverted from its name-shape
 *
 * `vtable+0x1c` returning **non-zero** aborts attribution. Every call site here treats
 * a true result as "ignore this damager". Reading it as "is a valid damager" flips
 * all three call sites at once.
 *
 * ## oClass 4239 has a second hop
 *
 * Alone among the parent-walk arms it stores its code and then follows
 * `src->+0x68 -> +0x30` to another object, re-runs the predicate there, and takes the
 * id from that object instead. On predicate failure it writes **-1** to `+0x24d0`,
 * overwriting the 5 it just stored, and returns 0.
 */
int playerWhoHitMe_Metropolis(unsigned char *p, unsigned char *source,
                              int recordOnReject)
{
    unsigned char *obj;
    unsigned char *sub;
    int walked = 0;
    int oClass;
    int code;

    obj = source ? (unsigned char *)vaGetFilteredDamagerGuberObject_Metropolis(source)
                 : 0;

    if (obj != 0) {
        int (*reject)(void *, int) =
            *(int (**)(void *, int))(*(unsigned char **)(obj + 0x14) + 0x1C);

        if (!reject(obj, *(int *)(p + P_HIT_FILTER))) {
            oClass = *(short *)(source + 0xAA);

            if (oClass == 4231)                      code = 2;
            else if (oClass == 4236)                 code = 4;
            else if (oClass == 4239)                 code = 5;
            else if (oClass == 4245)                 code = 1;
            else if (oClass >= 4246 && oClass < 4248) code = 3;
            else if (oClass == 4249)                 code = 6;
            else if (oClass == 4260)                 code = 7;
            else if (oClass == 6315)                 code = 10;
            else                                     code = -1;

            *(int *)(p + P_HIT_CAUSE) = code;
            *(int *)(p + P_HIT_ID) = *(int *)obj;
            return 1;
        }
        if (!recordOnReject) {
            return 0;
        }
        *(int *)(p + P_HIT_ID) = *(int *)obj;
        return 0;
    }

    while (source != 0 && *(unsigned char **)(source + 0xB8) != 0
           && *(unsigned char **)(source + 0xB8) != source) {
        oClass = *(short *)(source + 0xAA);

        if (oClass == 4231) {
            *(int *)(p + P_HIT_CAUSE) = 2;
        } else if (oClass == 4233) {
            *(int *)(p + P_HIT_CAUSE) = 4;
        } else if (oClass == 4234) {
            *(int *)(p + P_HIT_CAUSE) = 5;
        } else if (oClass == 4244) {
            *(int *)(p + P_HIT_CAUSE) = 1;
        } else if (oClass == 4246) {
            *(int *)(p + P_HIT_CAUSE) = 3;
        } else if (oClass == 4248) {
            *(int *)(p + P_HIT_CAUSE) = 6;
        } else if (oClass == 4260) {
            *(int *)(p + P_HIT_CAUSE) = 7;
        } else if (oClass == 6315) {
            *(int *)(p + P_HIT_CAUSE) = 10;
        } else if (oClass == 4239) {
            *(int *)(p + P_HIT_CAUSE) = 5;

            sub = *(unsigned char **)(source + 0x68);
            if (sub != 0 && *(unsigned char **)(sub + 0x30) != 0) {
                unsigned char *target = *(unsigned char **)(sub + 0x30);
                int (*reject)(void *, int) =
                    *(int (**)(void *, int))(
                        *(unsigned char **)(target + 0x14) + 0x1C);

                walked = 1;
                if (reject(target, *(int *)(p + P_HIT_FILTER))) {
                    *(int *)(p + P_HIT_CAUSE) = -1;
                    return 0;
                }
                *(int *)(p + P_HIT_ID) = **(int **)(sub + 0x30);
            }
        }
        /* oClass >= 6877: five distinct case boundaries, all with empty bodies. */

        if (walked) {
            return 1;
        }
        source = *(unsigned char **)(source + 0xB8);
    }

    if (walked) {
        return 1;
    }

    obj = (unsigned char *)vaGuberGetObjectByMoby_Metropolis(source);
    if (obj == 0) {
        return 1;
    }
    {
        int (*reject)(void *, int) =
            *(int (**)(void *, int))(*(unsigned char **)(obj + 0x14) + 0x1C);

        if (!reject(obj, *(int *)(p + P_HIT_FILTER))) {
            *(int *)(p + P_HIT_ID) = *(int *)obj;
            return 1;
        }
    }
    if (!recordOnReject) {
        return 0;
    }
    *(int *)(p + P_HIT_ID) = *(int *)obj;
    return 0;
}

/* playerWeaponEventQueueEnqueue  228 instructions
 * contract : (unsigned char *p, int flags, int when, int eventId, int slotIndex,
 *             const void *payload) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Claims a free slot in the player's ten-entry weapon-event array, fills it, and
 * inserts it into a timestamp-sorted list.
 *
 * ## Six arguments, and the sixth is read on only one path
 *
 * `$t1` is never written before its first read on the branch reached when the owner's
 * `+0x1a14` byte is zero -- so it is argument six, not scratch. On the *other* path
 * the function overwrites it with its own stack buffer and copies from there instead.
 * Two payload sources for one field.
 *
 * ## The slot array's bounds are provable from the code
 *
 * Ten iterations, stride 80, starting at `p + 0x40` -- ending exactly at `p + 0x360`,
 * which is the count byte. So the array and its counter are adjacent by construction
 * and the whole block is 0x40..0x361.
 *
 * ## Byte 2 means two different things
 *
 * In a live slot it is the weapon slot index, and **255 marks the slot free**. In the
 * wire buffer built at the same offset it is the owner's `+0x2544` player index. Same
 * offset, unrelated field -- so the local record and the packet are not the same
 * struct even though the first four bytes look identical.
 *
 * ## Two arguments are "-1 means compute it"
 *
 * `when == -1` becomes `session[296] + (int)(owner->+0x2544's frame counter * 16.666)`
 * -- a frame count converted to milliseconds through a float multiply by 50/3.
 * `eventId == -1` becomes the default from the weapon slot record's `+0x478`.
 * Neither is a flag; both are sentinels on ordinary value arguments.
 *
 * ## The class table is resolved three times, through the same two-step redirect
 *
 * `entry = &table[id]`, and if `playerHasWeaponUpgradeBit(owner, id)` then
 * `entry = &table[entry->+0x21]` instead. Three occurrences, all identical, all with
 * the redirect byte read as **signed**. Since the upgraded entry is reached by index
 * and not by pointer, a negative `+0x21` addresses backwards into the table -- which
 * is presumably why it is `lb` and not `lbu`.
 *
 * ## The middle resolve is a guard, not a lookup
 *
 * It fetches `entry->+0x04` and compares it to the oClass of the moby at
 * `owner + slot*80 + 0x450`. A mismatch abandons the whole registration -- the slot
 * is still filled and still queued, only the callback and the broadcast are skipped.
 *
 * ## The callback can rewrite the timestamp
 *
 * `entry->+0x70(moby, buffer)` runs, and then `buffer[4]` is copied back over the
 * slot's timestamp. So the class handler gets to reschedule its own event, and the
 * sort below sees the value it chose.
 *
 * ## The sorted insert never displaces the head
 *
 * The walk compares `node->next->time < newTime` and inserts after the last node that
 * satisfies it -- but it starts at the head and only replaces the head when the list
 * is **empty**. An event earlier than the current head is therefore inserted second,
 * not first. That is a genuine ordering quirk of the original, not a reading error:
 * the head's own timestamp is never compared.
 *
 * ## The broadcast is suppressed by a session flag, and ORs 0x80 into its own
 *
 * `session[368]` non-zero skips the send entirely. Otherwise `session[2004] | 0x80`
 * becomes the flags word -- so the bit is set at the call site rather than stored.
 */
void playerWeaponEventQueueEnqueue_Metropolis(unsigned char *p, int flags, int when,
                                              int eventId, int slotIndex,
                                              const void *payload)
{
    unsigned char buffer[48];
    unsigned char *slot;
    unsigned char *owner;
    unsigned char *entry;
    unsigned char *node;
    unsigned char *next;
    int record = slotIndex * 80;
    int i;

    if (p[P_EVT_COUNT] >= 10) {
        return;
    }

    slot = p + P_EVT_SLOTS;
    for (i = 0; i < 10; i++, slot += 80) {
        if (slot[2] != EVT_SLOT_FREE) {
            continue;
        }

        if (when == -1) {
            owner = *(unsigned char **)(p + P_EVT_OWNER);
            when = *(int *)(g_netSession + SESSION_CLOCK)
                   + (int)((float)*(int *)(owner + 0x2534) * 16.6666660f);
        }
        *(int *)(slot + 4) = when;

        if (eventId == -1) {
            owner = *(unsigned char **)(p + P_EVT_OWNER);
            *(unsigned short *)slot = *(unsigned short *)(owner + record + 0x478);
        } else {
            *(short *)slot = (short)eventId;
        }
        slot[2] = (unsigned char)slotIndex;
        slot[3] = (unsigned char)flags;
        *(int *)(slot + 0x20) = 0;

        owner = *(unsigned char **)(p + P_EVT_OWNER);
        if (owner[0x1A14] != 0) {
            int id = *(short *)slot;

            *(unsigned short *)&buffer[0] = *(unsigned short *)slot;
            *(int *)&buffer[4] = *(int *)(slot + 4);
            buffer[3] = (unsigned char)flags;
            *(int *)&buffer[8] = -1;
            buffer[2] = owner[0x2544];

            entry = g_weaponClasses + id * 128;
            if (playerHasWeaponUpgradeBit_Metropolis(owner, id)) {
                entry = g_weaponClasses + *(signed char *)(entry + 0x21) * 128;
            }
            if (*(void **)(entry + 0x70) == 0) {
                goto queue;
            }

            id = *(short *)slot;
            owner = *(unsigned char **)(p + P_EVT_OWNER);
            entry = g_weaponClasses + id * 128;
            if (playerHasWeaponUpgradeBit_Metropolis(owner, id)) {
                entry = g_weaponClasses + *(signed char *)(entry + 0x21) * 128;
            }
            owner = *(unsigned char **)(p + P_EVT_OWNER);
            if (*(short *)(entry + 4)
                != *(short *)(*(unsigned char **)(owner + record + 0x450) + 0xAA)) {
                goto queue;
            }

            id = *(short *)slot;
            entry = g_weaponClasses + id * 128;
            if (playerHasWeaponUpgradeBit_Metropolis(owner, id)) {
                entry = g_weaponClasses + *(signed char *)(entry + 0x21) * 128;
            }
            owner = *(unsigned char **)(p + P_EVT_OWNER);
            (*(void (**)(void *, void *))(entry + 0x70))(
                *(void **)(owner + record + 0x450), buffer);

            *(int *)(slot + 4) = *(int *)&buffer[4];
            memcpy(slot + 36, &buffer[0], 36);

            if (*(int *)(slot + 4) == -1) {
                *(int *)(slot + 4) = *(int *)(g_netSession + SESSION_CLOCK);
                *(int *)(slot + 40) = *(int *)(g_netSession + SESSION_CLOCK);
                goto queue;
            }
            if (*(int *)(g_netSession + SESSION_SUPPRESS) == 0) {
                netBroadcastPlayerEvent_base(
                    g_netSession[SESSION_FLAGS] | 0x80,
                    *(void **)(g_netSession + 4), -1, g_netEventContext, 36, buffer);
            }
            goto queue;
        }

        if (payload != 0) {
            memcpy(slot + 36, payload, 36);
        }

    queue:
        node = *(unsigned char **)(p + P_EVT_HEAD);
        if (node == 0) {
            *(unsigned char **)(p + P_EVT_HEAD) = slot;
        } else {
            for (;;) {
                next = *(unsigned char **)(node + 0x20);
                if (next == 0 || *(int *)(next + 4) >= *(int *)(slot + 4)) {
                    break;
                }
                node = next;
            }
            *(unsigned char **)(node + 0x20) = slot;
        }
        p[P_EVT_COUNT]++;
        return;
    }
}
