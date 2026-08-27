/* Recovered HUD texture group relocation and GS upload path (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* One base pointer, several parallel `int[]` arrays at fixed offsets from it. The
 * `*4` index scaling with three different displacements is what proves they are
 * parallel arrays rather than a struct: a struct of stride 4 could not also carry
 * three fields 0x20 apart. */
#define G_END_A     0x14   /* int[] -- cumulative end index into table A */
#define G_END_B     0x34   /* int[] -- cumulative end index into table B */
#define G_APPLIED   0x74   /* int[] -- the aligned byte base, 0 until applied */

/* Both entry tables have an 8-byte stride. */
#define E_SOURCE    0x00   /* word: source address; top bit is a flag, cleared on apply */
#define E_VRAM      0x04   /* halfword: assigned VRAM block (cursor >> 8) */
#define E_LOG_W     0x06   /* byte */
#define E_LOG_H     0x07   /* byte */

#define TEXTURE_PSM 27

extern int *g_hudTextureGroups;         /* 0x248378 */
extern unsigned char *g_hudTextureEntriesA; /* 0x248388 */
extern unsigned char *g_hudTextureEntriesB; /* 0x248384 */
extern unsigned char *g_hudDmaChainCursor;  /* 0x249150 -- gp+4112 AND absolute */
extern unsigned int g_hudVramCursorSeed;    /* 0x1fc608 */
extern unsigned int g_hudVramCursor;        /* 0x242cb0 -- gp-21648 */

extern void hudTextureApplyGroupBase_Metropolis(int group, int byteOffset); /* 0x45cec8 */
extern void hudTextureEmitUploadPacket_Metropolis(unsigned int source, int vramBlock,
                                                  int psm, int logW, int logH,
                                                  int immediate);           /* 0x45e690 */
extern void gsBuildTextureTransferSetup(void *buffer, short vramBlock, short widthIn64s,
                                        short psm, int zero8, int zero9,
                                        short width, short height);         /* 0x139ea0 */
extern void dmaWaitIdle(int channel);                                       /* 0x1264e0 */
extern void dmaSendPacketBlocking(void *buffer, unsigned int source);       /* 0x13a1c8 */

/* hudTextureApplyGroupBase_Metropolis  0x45cec8  352 bytes / 88 instructions
 * name     : TSV name retained.
 * contract : (int group, int byteOffset) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "source address" for `+0x00` is inferred from what
 *            `hudTextureEmitUploadPacket` does with the word (it becomes a DMA REF
 *            tag's address). The top-bit flag's meaning is not established.
 *
 * ## IT IS IDEMPOTENT THROUGH `G_APPLIED`, AND THAT IS THE WHOLE GUARD
 *
 *     lw   $3,0($4)            ; groups[G_APPLIED + group*4]
 *     bnez $3,return
 *
 * A group whose applied base is already nonzero is skipped entirely. A group legitimately
 * relocated to offset 0 would therefore be relocated again on every call -- and
 * `byteOffset` is rounded up to 16 before the test's value is stored, so only an
 * offset of exactly 0 produces that.
 *
 * ## THE STORE OF THE ROUNDED BASE HAPPENS BEFORE THE INDEX IS EVEN CHECKED
 *
 *     beqz $11,zero_start
 *     sw   $10,0($4)           ; ordinary beqz -- the delay slot always runs
 *
 * so `G_APPLIED[group]` is written on both arms of the group-0 test.
 *
 * ## THE RANGE IS CUMULATIVE: START COMES FROM THE PREVIOUS GROUP
 *
 * `start = group ? END[group-1] : 0`, `end = END[group]`, for both tables. The
 * group-0 arm reloads the base pointer from `0x248378` rather than reusing the copy
 * the other arm made -- two `lui`/`lw` pairs for one global, one per arm, in both
 * halves of the function.
 *
 * ## EACH ENTRY WORD IS WRITTEN TWICE, WITH A RELOADED TABLE BASE BETWEEN
 *
 *     lw   $2,0($4) / and $2,$2,$9 / sw $2,0($4)      ; $9 = 0x7fffffff
 *     lui  $3,0x25  / lw $3,-31864($3)               ; the SAME table base, reloaded
 *     addu $5,$5,$3 / lw $2,0($5) / addu $2,$2,$10 / sw $2,0($5)
 *
 * Clear the top bit and store; reload the base, re-read the word, add the group's
 * byte base, store again. Folding this into `(w & 0x7fffffff) + base` with one store
 * is semantically identical and emits four fewer instructions per entry.
 *
 * `0x7fffffff` has its top bit clear, so `lui`/`ori` is the correct materialisation.
 *
 * ## THE TWO HALVES ARE NEAR-IDENTICAL AND DIFFER IN THREE PLACES
 *
 * | | first half | second half |
 * |---|---|---|
 * | count array | `G_END_A` (`+0x14`) | `G_END_B` (`+0x34`) |
 * | entry table | `0x248388` | `0x248384` |
 * | early exit target | the second half | the return |
 *
 * Everything else -- register allocation included -- is the same. Written out twice
 * rather than factored, per the house rule; the `0x53f1f0` case is why.
 */
void hudTextureApplyGroupBase_Metropolis(int group, int byteOffset)
{
    int aligned;
    int i, end;

    if (g_hudTextureGroups[G_APPLIED / 4 + group] != 0) {
        return;
    }
    aligned = (byteOffset + 15) & ~15;
    g_hudTextureGroups[G_APPLIED / 4 + group] = aligned;

    /* --- first half: table A --- */
    i = group ? g_hudTextureGroups[G_END_A / 4 + group - 1] : 0;
    end = g_hudTextureGroups[G_END_A / 4 + group];
    while (i < end) {
        unsigned int *w = (unsigned int *)(g_hudTextureEntriesA + i * 8 + E_SOURCE);

        *w = *w & 0x7fffffffu;
        w = (unsigned int *)(g_hudTextureEntriesA + i * 8 + E_SOURCE);  /* reloaded */
        *w = *w + (unsigned int)aligned;
        i++;
    }

    /* --- second half: table B, same shape --- */
    i = group ? g_hudTextureGroups[G_END_B / 4 + group - 1] : 0;
    end = g_hudTextureGroups[G_END_B / 4 + group];
    while (i < end) {
        unsigned int *w = (unsigned int *)(g_hudTextureEntriesB + i * 8 + E_SOURCE);

        *w = *w & 0x7fffffffu;
        w = (unsigned int *)(g_hudTextureEntriesB + i * 8 + E_SOURCE);  /* reloaded */
        *w = *w + (unsigned int)aligned;
        i++;
    }
}

/* hudTextureUploadGroupEntries_Metropolis  0x45d060  296 bytes / 74 instructions
 * name     : TSV name retained.
 * contract : (int group, int byteOffset, int immediate) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `immediate` is named from how `hudTextureEmitUploadPacket` branches on
 *            it, which is read; the name is the inference.
 *
 * ## IT LAZILY APPLIES GROUP **ZERO**, NOT THE GROUP IT WAS ASKED ABOUT
 *
 *     lw    $3,116($2)         ; groups[G_APPLIED + group*4]
 *     bnez  $3,skip
 *     daddu $23,$6,$0
 *     jal   0x45cec8
 *     daddu $4,$0,$0           ; groupIndex = 0
 *
 * The test is on `group`; the call passes 0. `$5` is never reassigned before the
 * `jal`, so `byteOffset` is forwarded untouched. Whether relocating group 0 also
 * relocates `group` depends on the cumulative ranges -- for `group != 0` it does not.
 * Transcribed as read; this is the sort of thing that only looks deliberate once a
 * caller is read, and both callers are outside this batch.
 *
 * ## THE VRAM CURSOR IS SEEDED FROM ONE GLOBAL AND PUBLISHED TO ANOTHER
 *
 * Seeded once from `0x1fc608` before the loop, advanced by
 * `(1 << (logW + logH)) * 4` bytes per entry, and stored to `0x242cb0` in the
 * loop-back branch's **delay slot** -- so it is republished every iteration and once
 * more on the final pass. Four bytes per texel is where the `* 4` comes from.
 *
 * ## THE VRAM BLOCK IS COMPUTED BEFORE THE PACKET AND STORED AFTER IT
 *
 *     sra $18,$20,0x8          ; block = cursor >> 8, arithmetic
 *     ... jal 0x45e690 ...
 *     sh  $18,4($17)           ; entry->E_VRAM = block
 *
 * `$18` survives the call in a callee-saved register, and the store happens *after*
 * the packet that already consumed the same value as an argument. `sra`, not `srl`:
 * a cursor with its top bit set would sign-extend.
 *
 * ## THE ENTRY TABLE BASE IS RELOADED AFTER THE CALL
 *
 * Once before the `lbu`s and once after the `jal`, for the `sh`. Two loads of
 * `0x248384` per iteration.
 *
 * The shift amount `1 << (logW + logH)` is built in the `jal`'s delay slot
 * (`sllv $16,$22,$16`) from a register holding 1 -- `$22`, set once before the loop.
 */
void hudTextureUploadGroupEntries_Metropolis(int group, int byteOffset, int immediate)
{
    unsigned int cursor;
    int i, end;

    if (g_hudTextureGroups[G_APPLIED / 4 + group] == 0) {
        hudTextureApplyGroupBase_Metropolis(0, byteOffset);   /* group 0, not `group` */
    }

    cursor = g_hudVramCursorSeed;
    i = group ? g_hudTextureGroups[G_END_B / 4 + group - 1] : 0;
    end = g_hudTextureGroups[G_END_B / 4 + group];

    while (i < end) {
        unsigned char *e = g_hudTextureEntriesB + i * 8;
        int block = (int)cursor >> 8;
        int logW = e[E_LOG_W];
        int logH = e[E_LOG_H];

        hudTextureEmitUploadPacket_Metropolis(*(unsigned int *)(e + E_SOURCE), block,
                                              TEXTURE_PSM, logW, logH, immediate);
        cursor += (unsigned int)(1 << (logW + logH)) * 4;
        e = g_hudTextureEntriesB + i * 8;                      /* base reloaded */
        *(short *)(e + E_VRAM) = (short)block;
        i++;
        g_hudVramCursor = cursor;      /* in the loop-back branch's delay slot */
    }
}

/* hudTextureEmitUploadPacket_Metropolis  0x45e690  368 bytes / 92 instructions
 * name     : TSV name retained.
 * contract : (unsigned int source, int vramBlock, int psm, int logW, int logH,
 *             int immediate) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x139ea0`, `0x1264e0` and `0x13a1c8` are all below the overlay base, so
 *            they are base-ELF routines whose contracts are not readable here. Their
 *            argument names are inferred from what this function marshals. The DMA
 *            tag ids are read from the constants; the GS semantics are not verified.
 *
 * ## TWO MUTUALLY EXCLUSIVE MODES, SELECTED BY THE LAST ARGUMENT
 *
 * | `immediate` | buffer | tail |
 * |---|---|---|
 * | 0 | the shared DMA chain at `*0x249150` | appends a second tag pair, returns |
 * | nonzero | 144 bytes of this function's own stack frame | `dmaWaitIdle(0)` then `dmaSendPacketBlocking` |
 *
 * `$16` holds the buffer and is chosen by the two branches at 0x45e6d4 and 0x45e72c;
 * the chain arm sets `$16 = chain + 16`, the immediate arm sets `$16 = $29`. Both then
 * run the same `0x139ea0` setup call.
 *
 * ## THE CHAIN CURSOR IS ADVANCED BY 112 FIRST AND 16 SECOND
 *
 *     addiu $2,$3,112 / addiu $16,$3,16 / sw $2,4112($28)
 *     ... later ...
 *     addiu $2,$2,16  / sw $2,4112($28)
 *
 * So `0x139ea0` writes into `chain + 16 .. chain + 111` -- 96 bytes, six qwords, which
 * is exactly the `qwc = 6` in the tag written at `chain + 0`. The second block then
 * lands at the *new* cursor and advances by one more qword.
 *
 * ## THE CURSOR GLOBAL IS RELOADED FOR EVERY SINGLE STORE
 *
 *     lui $3,0x25 / lw $3,-28336($3) / sw $2,0($3)
 *     lui $2,0x25 / lw $2,-28336($2) / sw $0,4($2)
 *     lui $3,0x25 / lw $3,-28336($3) / sw $0,8($3)
 *     lui $2,0x25 / lw $2,-28336($2) / sw $4,12($2)
 *     lui $3,0x25 / lw $3,-28336($3) / addiu $2,$3,112
 *
 * Five reloads to write four consecutive words of one 16-byte tag, and the same shape
 * again in the second block. Nine `lui`/`lw` pairs for one pointer. It is also written
 * `$gp`-relative (`sw $2,4112($28)`) and read absolutely (`lw ...,-28336($1)`) -- the
 * same address, both modes, third occurrence of that in this cluster.
 *
 * ## THE TAGS
 *
 *     first  block: 0x10000006 at +0, 0 at +4, 0 at +8, 0x50000006 at +12
 *     second block: (0x30000000 | qwc) at +0, source at +4, 0 at +8,
 *                   (0x50000000 | qwc) at +12
 *
 * with `qwc = 1 << (logW + logH - 4)` -- the texel count divided by four texels per
 * qword. Tag id 3 with the source in the address field is a REF transfer; the
 * trailing `0x5...` word carries the same count. All four constants have their top bit
 * clear and are built `lui`/`ori`.
 *
 * ## `movz` CLAMPS THE 64-PIXEL WIDTH TO AT LEAST ONE
 *
 *     sllv $3,$7,$13           ; 1 << logW
 *     sra  $12,$3,0x6          ; / 64
 *     slt  $3,$0,$12           ; 0 < that
 *     movz $12,$7,$3           ; WRITES WHEN $3 IS ZERO -> $12 = 1
 *
 * So any texture narrower than 64 pixels reports a width of one 64-pixel unit rather
 * than zero. Reading `movz` the other way clamps exactly the wrong cases.
 *
 * ## FIVE ARGUMENTS ARE SIGN-EXTENDED THROUGH A SHIFT PAIR
 *
 *     sll $5,$5,0x10 / ... / sra $5,$5,0x10
 *
 * for `$5`, `$6`, `$7`, `$10` and `$11` -- the `0x139ea0` call takes `short`s. All five
 * `sll`s are issued before all five `sra`s, interleaved with the `sllv`s that produce
 * the values, so the scheduling does not group them per argument.
 */
void hudTextureEmitUploadPacket_Metropolis(unsigned int source, int vramBlock, int psm,
                                           int logW, int logH, int immediate)
{
    unsigned char stackPacket[144];
    unsigned char *buffer;
    int widthIn64s = (1 << logW) >> 6;
    int qwc = 1 << (logW + logH - 4);

    if (widthIn64s <= 0) {
        widthIn64s = 1;            /* movz: written when the compare is zero */
    }

    if (immediate == 0) {
        unsigned char *chain = g_hudDmaChainCursor;

        *(unsigned int *)(chain + 0) = 0x10000006u;
        *(unsigned int *)(chain + 4) = 0u;
        *(unsigned int *)(chain + 8) = 0u;
        *(unsigned int *)(chain + 12) = 0x50000006u;
        buffer = chain + 16;
        g_hudDmaChainCursor = chain + 112;
    } else {
        buffer = stackPacket;
    }

    gsBuildTextureTransferSetup(buffer, (short)vramBlock, (short)widthIn64s, (short)psm,
                                0, 0, (short)(1 << logW), (short)(1 << logH));

    if (immediate == 0) {
        unsigned char *chain = g_hudDmaChainCursor;

        *(unsigned int *)(chain + 0) = 0x30000000u | (unsigned int)qwc;
        *(unsigned int *)(chain + 4) = source;
        *(unsigned int *)(chain + 8) = 0u;
        *(unsigned int *)(chain + 12) = 0x50000000u | (unsigned int)qwc;
        g_hudDmaChainCursor = chain + 16;
        return;
    }

    dmaWaitIdle(0);
    dmaSendPacketBlocking(buffer, source);
}
