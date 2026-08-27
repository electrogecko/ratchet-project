/* Unnamed moby-state flag callbacks
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern Moby *g_miniRocketOwnerTable_Metropolis[][24];                   /* 0x386820, 0x60 row stride */

/* func_003EA7C8  22 instructions
 * contract : (owner) -> void; mirror a linked live moby's flag one into owner flags 0x41
 * confidence: high -- two pointer gates, terminal-state exclusions, halfword flags, and masks are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_003EA7C8(Moby *owner)
{
    Moby *linked;
    unsigned short flags;

    if (owner->pVar == 0)
        return;
    linked = *(Moby **)owner->pVar;
    if (linked == 0 || linked->state == 0xFE || linked->state == 0xFD)
        return;

    flags = *(unsigned short *)((unsigned char *)owner + 0x34);
    if ((*(unsigned short *)((unsigned char *)linked + 0x34) & 1) != 0)
        flags |= 0x41;
    else
        flags &= ~0x41u;
    *(unsigned short *)((unsigned char *)owner + 0x34) = flags;
}

/* func_003F9698  25 instructions
 * contract : (unused0,unused1,unused2,event) -> 3; latch event byte one into a live table moby's empty pvar byte 0x6c
 * confidence: high -- byte indexes, 0x60 row stride, terminal-state exclusions, zero-only latch, and return are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * risks    : both byte indexes are unchecked before indexing the global table
 */
int func_003F9698(int unused0, int unused1, int unused2, unsigned char *event)
{
    Moby *moby = g_miniRocketOwnerTable_Metropolis[event[2]][event[0]];

    (void)unused0;
    (void)unused1;
    (void)unused2;
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
        unsigned char *pvar = (unsigned char *)moby->pVar;
        if (pvar[0x6C] == 0)
            pvar[0x6C] = event[1];
    }
    return 3;
}
