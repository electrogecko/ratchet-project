/* The memory-card save/load state machine (Task 17, semantic reconstruction --
 * not linked).  Brief: .agents/tasks/17_ui_widget_cluster.md
 *
 * The TSV symbol is `uiMenuUpdateTransitionState_Metropolis`, which is the only
 * reason this function is in the `ui` backlog.  It is not a menu transition.
 */
#include "uya_overlay_types.h"

/* The context object at 0x1a4560.  `func/save_buffer_build_apply_and_dirty_write.c`
 * names seven separate globals that are all fields of it:
 *
 *   g_saveProfileSummaryTable_Metropolis   0x1a4560     0   (the object itself)
 *   g_saveSelectedCard_Metropolis          0x1a46a8  +328
 *   g_saveCurrentProfileIndex_Metropolis   0x1a46ac  +332
 *   g_saveWritePhase_Metropolis            0x1a46bc  +348
 *   g_saveIoState_Metropolis               0x1a46c4  +356
 *   g_saveIoCard_Metropolis                0x1a46c8  +360
 *   g_saveWriteBuffer_Metropolis           0x1a46d4  +372
 *   g_saveDirtyWriteRequested_Metropolis   0x1a46dc  +380
 *
 * Everything below +320 is an array of 160-byte slots indexed by `+332`.  Every
 * field is named by OFFSET; nothing here tells us more than that.
 */
extern unsigned char g_saveCtx_Metropolis[];       /* 0x1a4560 */

#define SL_STRIDE  160
#define SL_PORT      0   /* int   -- first arg to every card call */
#define SL_SLOT      4   /* int   -- second arg */
#define SL_OUT8      8   /* int   -- written by mcCall_0x13b958 */
#define SL_OUT12    12   /* int   -- ditto; free blocks, by use */
#define SL_TYPE     16   /* int   -- card type; 0 means absent */
#define SL_OUT20    20   /* int   -- ditto */
#define SL_CODE     24   /* short -- the slot's status code */
#define SL_RETRY    26   /* short -- retry counter, capped at 4 */
#define SL_HITS     28   /* int   -- per-slot event counter */
#define SL_TOTAL    32   /* int   -- block total from the directory scan */
#define SL_RESULT   36   /* int   -- mismatch count / apply result */
#define SL_SIZE_A   40   /* int   -- measure(0x3b6b48) as stored on the card */
#define SL_SIZE_B   44   /* int   -- measure(0x3b6dd8) as stored on the card */
#define SL_M48      48
#define SL_M76      76
#define SL_M104    104
#define SL_M132    132

#define CX_ASYNC_A  320
#define CX_ASYNC_B  324  /* the card library's last return code */
#define CX_CARD     328
#define CX_CUR      332
#define CX_SUB      336
#define CX_PENDING  340
#define CX_FD       344
#define CX_STATE    348  /* OUTER state -- the 36-entry switch */
#define CX_PHASE    352  /* sub-state -- EIGHT different switches */
#define CX_QSTATE   356
#define CX_QSLOT    360
#define CX_ERR      364
#define CX_ERRSLOT  368
#define CX_BUF      372
#define CX_LEN      376
#define CX_DIRTY    380
#define CX_SCAN     384
#define CX_TICKS    388
#define CX_BLOCKS   392

#define CTX(off)   (*(int *)(g_saveCtx_Metropolis + (off)))
#define SLOTP(i)   ((char *)g_saveCtx_Metropolis + (i) * SL_STRIDE)
#define CUR()      SLOTP(CTX(CX_CUR))
#define CURH(off)  (*(short *)(CUR() + (off)))
#define CURW(off)  (*(int *)(CUR() + (off)))

extern unsigned char g_saveChunkDescA_Metropolis[];   /* 0x3b6b48 */
extern unsigned char g_saveChunkDescB_Metropolis[];   /* 0x3b6dd8 */
extern unsigned char g_saveXferBufA_Metropolis[];     /* 0x22e3e0 */
extern unsigned char g_saveXferBufB_Metropolis[];     /* 0x2243e0 */
extern unsigned char g_saveDirBlock_Metropolis[];     /* 0x22e3e8 */
extern unsigned char g_saveApplyDesc_Metropolis[];    /* gp-20280 = 0x243248 */
extern unsigned char g_saveDirEntries_Metropolis[];   /* 0x264f00, stride 64 */
extern unsigned char g_saveEventFlags_Metropolis[];   /* 0x1a4790, word at +72 */
extern short         g_saveAbortRequest_Metropolis;   /* 0x2257e4 */
extern int           g_saveStreamHandle_Metropolis;   /* 0x1f11e4 */
extern unsigned char g_saveStreamBlock_Metropolis[];  /* 0x1f0b80 */

/* Literals that ARE in this image (.lit runs 0x241b80..0x247e70). */
extern char g_saveNamePrefix_Metropolis[];   /* 0x243238 = "save" */
extern char g_saveNameSuffix_Metropolis[];   /* 0x243240 = ".bin" */
extern char g_saveFmt243248[];               /* 0x243248 */
extern char g_saveFmt243250[];               /* 0x243250 */
extern char g_saveFmt243270[];               /* 0x243270 */
extern char g_saveFmt243290[];               /* 0x243290 */
extern char g_saveFmt2432b0[];               /* 0x2432b0 */
extern char g_saveFmt2432d0[];               /* 0x2432d0 */
extern char g_saveFmt2432f0[];               /* 0x2432f0 */
extern char g_saveFmt243310[];               /* 0x243310 */

/* Literals that are NOT in this image.  Every one sits below .lit's start and
 * no PT_LOAD segment covers it, so the bytes are simply absent -- they belong
 * to the base executable.  Declared by address and left unread.  Do not guess.
 */
extern char g_saveStr241378[], g_saveStr241390[], g_saveStr2413a8[];
extern char g_saveStr2413bd[], g_saveStr2413c8[], g_saveStr2413dd[];
extern char g_saveStr2413e8[], g_saveStr2413fd[], g_saveStr241418[];
extern char g_saveStr24142d[], g_saveStr241438[], g_saveStr24145c[];

/* The base executable's memory-card library.  None of these is in this image,
 * so every contract is inferred from the call sites in THIS function and
 * nothing else.  Named by address for that reason.
 */
extern int mcCall_0x13b320(int port, int slot, const char *name);
extern int mcCall_0x13b358(int fd);
extern int mcCall_0x13b418(int fd, int offset, int whence);
extern int mcCall_0x13b5a8(int fd, const void *buf, int len);
extern int mcCall_0x13b6c0(int fd, const void *buf, int len);
extern int mcCall_0x13b838(int a, int *outA, int *outB);
extern int mcCall_0x13b958(int port, int slot, int *a, int *b, int *c);
extern int mcCall_0x13bad8(int port, int slot, const char *name, int a,
                           int count, void *out);
extern int mcCall_0x13bc30(int port, int slot);
extern int mcCall_0x13bd00(int port, int slot, const char *name);
extern int mcCall_0x13be30(int port, int slot);
extern int mcCall_0x13b1f8(int port, int slot, const char *name, int mode);

extern int  sprintfLike(char *dst, const char *format, ...);   /* 0x120048 */
extern int  strcmpLike(const char *a, const char *b);          /* 0x1205b0 */
extern int  strcatLike(char *dst, const char *src);            /* 0x1206f4 */
extern int  strncmpLike(const char *a, const char *b, int n);  /* 0x120b70 */
extern void memsetLike(void *dst, int value, int bytes);       /* 0x11d534 */

extern int   saveBufferMeasureChunkList_Metropolis(const void *desc);   /* 0x468990 */
extern int   saveBufferValidateChecksum_Metropolis(const void *header); /* 0x468a70 */
extern int   saveBufferBuildFromChunkList_Metropolis(void *dst, int flags,
                                                     const void *desc); /* 0x468ab0 */
extern int   saveBufferCacheProfileSummary_Metropolis(const void *src, int slot,
                                                      int index);       /* 0x468bc8 */
extern int   saveBufferApplyChangedChunks_Metropolis(const void *base,
                                                     const void *src, int index,
                                                     const void *desc); /* 0x468c80 */
extern void  sceneResetCachedTransitionSelections_Metropolis(void);     /* 0x468fe0 */
extern void  levelStreamResolveBackBufferOffset_Metropolis(int offset,
                                                           void **out); /* 0x45b3a0 */
extern void  assetStartAsyncTransfer_Metropolis(void *dst, int src, int len);
                                                                        /* 0x487640 */

/* ==========================================================================
 * uiMenuUpdateTransitionState_Metropolis  0x466508  9340 bytes / 2335 words
 * proposed: name retained == TSV_symbol 0x466508
 * contract: (void) -> void
 * confidence: high on control flow, the context layout and the nine tables;
 *             LOW on every base-library contract (see RISKS)
 * matchable: unknown -- prior human status retained below
 * hand_reason: not yet -- see RISKS
 * elisions: none.  All 2335 words are listed, the only easy thing here.
 *
 * ---------------------------------------------------------------------------
 * THE NAME IS WRONG, FOR THE SECOND FUNCTION RUNNING.
 *
 * Batch 60's `uiRenderPlayerRosterCallback` turned out to be the weapon
 * quick-select wheel.  This one is not a menu transition either: it is the
 * memory-card save/load state machine.  The callee set settles it before a
 * branch is read -- `saveBufferMeasureChunkList` fourteen times,
 * `saveBufferApplyChangedChunks` three, `saveBufferValidateChecksum` twice,
 * `saveBufferBuildFromChunkList`, `saveBufferCacheProfileSummary`,
 * `sceneResetCachedTransitionSelections`, plus fifty-one calls into the base
 * executable's `0x13b***` library.  `0x243238` is `"save"`, `0x243240` is
 * `".bin"`, and they are compared four bytes at a time against directory
 * entries either side of a digit.
 *
 * Two misleading TSV names in a row is now a pattern worth stating: in this
 * overlay a symbol name is evidence about where a function was *found*, not
 * about what it does.
 * ---------------------------------------------------------------------------
 * NINE JUMP TABLES.  EIGHT SWITCH ON THE SAME WORD.
 *
 *   #  dispatch   base       n   selector
 *   1  0x46658c   0x39ce60   36  CTX(CX_STATE)
 *   2  0x4668b4   0x39cef0    6  CTX(CX_PHASE)
 *   3  0x466e18   0x39cf10   26  CTX(CX_PHASE)
 *   4  0x466f78   0x39cf80   18  CTX(CX_PHASE) - 5
 *   5  0x4670a0   0x39cfd0   18  CTX(CX_PHASE) - 6
 *   6  0x467398   0x39d020    5  CTX(CX_PHASE)
 *   7  0x46762c   0x39d040    9  CTX(CX_PHASE)
 *   8  0x467ac8   0x39d070   11  CTX(CX_PHASE)
 *   9  0x468628   0x39d0a0    5  CTX(CX_PHASE) / 5
 *
 * `CX_PHASE` therefore has no single meaning.  Phase 5 in outer state 10 is a
 * different thing from phase 5 in outer state 16.  Do NOT build one enum for
 * it; that is the most inviting mistake here and it would be wrong in eight
 * places at once.
 *
 * Every table was read out of the ELF with `rd.py`.  Table 1 puts cases 21 and
 * 22 BELOW cases 13 and 14 in address order, and cases 14 and 23 share one
 * body at 0x467608.  Block order gives both of those wrong.
 * ---------------------------------------------------------------------------
 * FIVE PASSES OF FOUR PHASES, PROVEN TWICE BY DIFFERENT ARITHMETIC.
 *
 * Table 3 is a four-target group (466f50 / 46704c / 4671e4 / 46726c) repeated
 * five times at cases 5-8, 9-12, 13-16, 17-20 and 22-25, with case 21 breaking
 * out and the fifth repeat ending at 0x4672e4 instead.  Tables 4 and 5 confirm
 * it independently: both are 18 entries with only indices 0, 4, 8, 12 and 17
 * live and everything else routed to a shared default.  Table 4's selector is
 * `CX_PHASE - 5` so it fires on {5, 9, 13, 17, 22}; table 5's is
 * `CX_PHASE - 6` so it fires on {6, 10, 14, 18, 23}.
 *
 * **The five passes are NOT in literal order.**  Table 4's live indices map to
 * bodies 466f80, 466f98, 466fc8, 466fe0, 466fb0 -- so phase 13 uses the
 * literal at 0x241418 and phase 22 uses 0x2413e8, i.e. the third and fifth
 * passes are swapped relative to the order the bodies appear in the listing.
 * Reading the bodies top to bottom and assuming they pair with phases 5, 9,
 * 13, 17, 22 in order gets two of the five wrong.  This is exactly why the
 * tables are read and not inferred.
 *
 * Table 5's five bodies are what make the passes distinct:
 *
 *   | phase | buffer                                     | length                 |
 *   |---|---|---|
 *   |  6 | `*(int *)s84 + s84[0]`                         | 964                    |
 *   | 10 | `s84 + s84[2]`                                 | `s84[3]`               |
 *   | 14 | `saveBufferBuildFromChunkList(0x22e3e0, ...)`  | its return             |
 *   | 18 | `measure(A) + measure(B)*37 + 8`               | ditto                  |
 *   | 23 | `0x24145c`                                     | `(600 - blocks) << 10` |
 *
 * and each accumulates `(len + 1023) >> 10` into `CX_BLOCKS` -- rounding up to
 * 1 KB card blocks against a 600-block budget.
 * ---------------------------------------------------------------------------
 * FOURTEEN ERROR MAPS THAT LOOK IDENTICAL AND ARE NOT.
 *
 * A comparison chain over the library's return code appears at 0x466be4,
 * 0x466d64, 0x467234, 0x467438, 0x46751c, 0x4676f4, 0x4677ac, 0x4678c4,
 * 0x4679c0, 0x467b54, 0x467c6c, 0x467d94, 0x46801c, 0x46814c and 0x4682f4.
 * Each maps the same negative codes onto a DIFFERENT set of outputs:
 *
 * CORRECTED IN FULL.  Every row below was produced by SIMULATING the site's
 * instructions with delay slots honoured, not by reading the constants in
 * source order.  An earlier hand-built version of this table had the last two
 * columns swapped at EVERY site, and sixteen case bodies were written from it.
 * The reason is the shape every chain ends with:
 *
 *     bne   $x,$2,<join>      ; $2 holds -2
 *     addiu $2,$0,<A>         ; ORDINARY delay slot -> runs on BOTH paths
 *     addiu $2,$0,<B>         ; reached only when the code IS -2
 *   <join>:
 *     sw    $2,364(...)
 *
 * `A` sits beside the `-2` comparison and is the DEFAULT; `B` sits below it and
 * is the `-2` case.  Reading them in source order gets both backwards.
 *
 *   site      -7     -6   -5     -4     -3     -2   default
 *   466af8    --     --   --     (**)   --     3    4
 *   466be4    10000  --   10001  10002  10003  3    4
 *   466d64    --     --   10001  10004  10005  3    4
 *   466ea4    --     --   --     (*)    7      6    13
 *   467234    --     --   --     8      7      6    13
 *   467438    --     --   16     15     --     14   18
 *   46751c    --     17   16     15     --     14   18
 *   4676f4    20     --   21     22     23     24   28
 *   4677ac    --     --   21     25     26     24   28
 *   4678c4    --     --   21     25     26     24   28
 *   4679c0    --     --   21     25     26     24   28
 *   467b54    30     --   31     32     33     34   38
 *   467c6c    --     --   31     35     36     34   38
 *   467d94    --     --   31     35     36     24   28
 *   46801c    --     --   --     40     41     42   45
 *   46814c    --     --   48     49     50     51   52
 *   4682f4    --     --   --     56     57     58   59
 *
 * The `-7` and `-6` entries are handled BEFORE the site address -- 0x466bdc and
 * 0x467514 respectively -- which is why a simulation started at the site misses
 * them.  Both were confirmed by hand.
 *
 * (*)  0x466ea4 (state 10.2) treats BOTH 0 and -4 as success: `CX_PHASE = 3`
 *      and a plain return with no error published.
 * (**) 0x466af8 (state 8 phase 0) is shaped differently from the rest and was
 *      written correctly the first time.  Its -4 and its non-negative arms both
 *      reset without publishing an error.
 *
 * 0x4677ac, 0x4678c4 and 0x4679c0 are IDENTICAL to one another -- the only
 * agreeing rows in the table, and 0x4678c4/0x4679c0 are byte-identical chains.
 * Everything else disagrees somewhere, several omit codes their neighbours
 * handle, and 467d94 differs from 467c6c only in the last two columns.  That is
 * why they are
 * transcribed one at a time below instead of folded into a helper.  They look
 * like fourteen copies of one function; they are fourteen functions with one
 * shape.  This is the near-identical-block rule at its largest scale in the
 * cluster.
 * ---------------------------------------------------------------------------
 * `mtlo` USED TO PRESEED A `madd` ACCUMULATOR.
 *
 *     468504:  addiu $2,$7,28          ; &ctx[28]
 *     46850c:  mtlo  $2                ; seed LO with an ADDRESS
 *     ...
 *     46854c:  madd  $3,$3,$10         ; LO += CX_CUR * 160; rd = $3 = LO
 *     468550:  lw    $2,0($3)
 *
 * `mtlo` puts a base address into the multiplier's accumulator so that a later
 * three-operand `madd` performs the multiply and the add in one instruction
 * and delivers `&slot[SL_HITS]` in `$3`.  The multiplier is being used as a
 * general adder.  This is the first sighting of the idiom in the cluster, and
 * no plain C expression will produce it -- flagged as a byte-match hazard, not
 * as something the reconstruction can express.
 * ---------------------------------------------------------------------------
 * TWO DIRECTORY WALKS THAT ARE NOT COPIES OF EACH OTHER.
 *
 * 0x468500 (state 27) and 0x4687c0 (state 31) walk a variable-length record
 * list with the same stride idiom.  Both are FIND-FIRST scans: every path out
 * of the `type == 10` arm leaves the loop, so neither accumulates across
 * entries.  The loop only continues on the `type != 10` back-edge.
 *
 * The stride, identical in both and transcribed exactly:
 *
 *     addiu $4,$2,3          ; len + 3
 *     slt   $3,$5,$4         ; $5 = -1, so: (len + 3) > -1, i.e. len >= -3
 *     addiu $2,$2,6          ; len + 6
 *     movn  $2,$4,$3         ; movn writes on NONZERO -> len+3 when in range
 *     sra   $2,$2,2 / sll $2,$2,2
 *     addiu $2,$2,8
 *
 * so it is `(((len >= -3 ? len + 3 : len + 6) >> 2) << 2) + 8` with an
 * ARITHMETIC shift.  The `+6` arm is the negative-length correction; writing
 * this as `((len + 3) & ~3) + 8` is right only for non-negative lengths.
 *
 * Where they differ:
 *
 * - Cursor.  Both start at `block + 8`.  Walk 2 then advances its cursor by a
 *   further 8 INSIDE the match arm (`addiu $6,$6,8` at 0x4687ec) before any
 *   byte test, so its `+41/+29/+37/+45/+28` offsets are relative to the
 *   advanced cursor -- `entry+49/+37/+45/+53/+36` from the record start.
 *   Walk 1 does not advance, and tests `entry+39`.
 * - Flag word.  Walk 1 sets 0x40, then 0x41 on the deeper path.  Walk 2 sets
 *   0x80, then 0x82, then 0x4, 0x8, 0x10, 0x20 down a chain of four further
 *   byte tests -- all within ONE record, not once per record.
 * - Address arithmetic.  Walk 1 computes `&slot[SL_HITS]` with the
 *   `mtlo` + three-operand `madd` idiom described above.  Walk 2 uses plain
 *   `mult` + `addu`, FOUR separate times, recomputing `CTX(CX_CUR) * 160` at
 *   each of its four increment sites.  Same address, two different shapes.
 * - Walk 2's four byte tests are a `beqzl` chain whose delay slots preload the
 *   NEXT test's byte, and whose fall-through paths end by loading the same
 *   byte.  Both arms arrive with it loaded; the operand order in the listing
 *   does not pair with the flag stored beside it.  Same trap as the four
 *   `strcmp` flags in the state 8 scan.
 *
 * The `mtlo` seeding in walk 1 is only correct BECAUSE the walk exits on the
 * first match: `LO` is seeded once outside the loop, so a second pass through
 * the `madd` would accumulate into an already-advanced accumulator.  Anything
 * that turns walk 1 into a loop over all matches is wrong at the machine level,
 * not just stylistically.
 * ---------------------------------------------------------------------------
 * SHARED TAILS ENTERED IN THEIR MIDDLE.
 *
 * Predecessor lists below are COMPLETE -- every branch in the function was
 * enumerated, not sampled.
 *
 *     467214:  lw   $4,344($16)     ; $4 = CX_FD
 *     467218:  sw   $2,364($16)     ; CX_ERR = $2
 *     46721c:  jal  0x13b358        ; close(fd)
 *
 * 0x467214 has SEVEN predecessors, all `bgez` whose ordinary delay slot loads
 * the code into `$2`: 0x4677a4, 0x4678bc and 0x4679b8 pass 27; 0x467c64 and
 * 0x467d8c pass 37; 0x468144 passes 47; 0x4682ec passes 55.
 *
 * 0x46721c has exactly ONE predecessor, 0x467d10, and it is a `bnel` whose
 * likely delay slot is `lw $4,344($16)` -- a copy of 0x467214's own first
 * instruction.  So that path performs the LOAD itself and skips only the
 * STORE: it closes the file and resets **without publishing an error code**,
 * while all seven visually similar cases publish one.  The entry point is
 * 0x46721c rather than 0x467218 precisely because the delay slot already did
 * the load.  A reader who treats these as one block invents an error retail
 * does not report.
 *
 * 0x466d48 (`lw $4,344($17)`) also has exactly ONE predecessor: 0x468014,
 * `bgez $3` with 11 in its delay slot.  0x4676c8 has ONE: 0x467044, an
 * unconditional `beqz $0` whose delay slot is `sw $3,344($16)`, so its
 * `addiu $2,$2,1` acts on whatever that single caller left in `$2` -- there is
 * no second caller to disagree with.
 *
 * 0x4682a0 has three predecessors, all unconditional with a `nop` delay slot
 * (0x466e9c, 0x46741c, 0x468118).  `Lreset_all` at 0x4686c4 has nineteen.
 * ---------------------------------------------------------------------------
 * SMALLER THINGS, ALL VERIFIED.
 *
 * - The pending-async store is in a delay slot: `sw $2,340($16)` at 0x466574
 *   runs on both arms of the range check, including the out-of-range arm that
 *   returns immediately having started nothing.
 * - The exit is a FIVE-INSTRUCTION STAIRCASE, not three blocks.  Counted from
 *   the listing, with the number of branch sites that enter at each step:
 *
 *       468944:  addiu $3,$18,17760   ; $3 = ctx                    <-  1
 *       468948:  addiu $2,$0,29       ; $2 = 29
 *       46894c:  sw    $2,348($3)     ; CTX(CX_STATE) = $2          <-  2
 *       468950:  sw    $0,340($3)     ; CTX(CX_PENDING) = 0         <-  2
 *       468954:  ld    $16,112($29)   ; epilogue                    <- 44
 *       468958:  ld    $17,120($29)                                 <- 43
 *       46895c:  ld    $18,128($29)                                 <-  2
 *
 *   Each entry point SKIPS a side effect, and that is the whole point of the
 *   shape: entering at 0x46894c publishes a state the caller already put in
 *   `$2`; entering at 0x468950 publishes no state at all; entering at 0x468954
 *   also clears nothing.  The 43 sites entering at 0x468958 are branch-likely
 *   exits that restored `$16` in their own delay slot.  Routing a `return` to
 *   the wrong step of this staircase silently adds or drops a store.
 * - `CTX(CX_CUR) * 160` is rebuilt at every single use.  State 1 alone
 *   recomputes it eight times in twenty-four instructions to write eight
 *   fields of one slot.  The C keeps that shape; hoisting it will not match.
 * - The directory scan's four `strcmp` flags are shifted one call left by a
 *   delay slot, so the operand printed on a `jal` line is not the one the
 *   neighbouring `movz` tests.  See the batch-61 note in the progress file.
 * - The frame slot at `$29+0` is BOTH the `sprintf` filename scratch and, in
 *   the directory scan, a four-word `found[]` array cleared by `memsetLike`.
 *   One slot, two types, chosen by outer state.
 * - State 8 phase 0's `count <= 0` path stores `-2` into `slot[SL_CODE]` at
 *   0x466af0 and then, if `count >= 0`, stores `-2` again at 0x466b20 -- `$4`
 *   still holds it and nothing reassigned it, though `$2` was loaded with -4
 *   four instructions earlier.  Both stores transcribed.
 * - 0x468388's `div` takes both `mflo` and `mfhi`; the remainder in `$6` is
 *   never read.  A dead `mfhi`.  Keep it.
 * - State 16 phases 6 and 7 read `ctx[40]` and `ctx[44]` directly off the
 *   header, NOT off `CUR()`.  Those are slot 0's `SL_SIZE_A`/`SL_SIZE_B`
 *   reached without the index.  Written as the code has them.
 * ---------------------------------------------------------------------------
 * WHERE THIS TRANSCRIPTION IS WEAKEST -- read this before trusting a line.
 *
 * The control flow, the nine tables, the context layout, the error maps and the
 * directory scan are worked out instruction by instruction and I stand behind
 * them.  A follow-up pass closed three of the four items that used to be listed
 * here -- both directory-walk shapes, state 29's arithmetic, and the final
 * shared-tail staircase -- and in doing so found two defects in what had been
 * published as settled:
 *
 *   - state 10.2 had the -2 and default error codes SWAPPED (see the case body)
 *   - state 29 folded table-9 index 4 and index >= 5 into one `default`, which
 *     invents a buffer clear the out-of-range path does not perform
 *
 * Both are fixed above.  Both were delay-slot and shared-tail mistakes of
 * exactly the kind this header warns about, which is the argument for reading
 * regions twice rather than for trusting a confident tone.
 *
 * A second follow-up pass then closed the last two items -- the loop shapes and
 * the interior tail routing -- and found two more defects in the walks:
 *
 *   - both walks took their record stride from the TYPE word instead of the
 *     length at `rec + 4`, so they stepped by the wrong amount
 *   - walk B's `rec[28] == 0` arm jumped past the CX_PHASE increment, which no
 *     path in retail does
 *
 * Both are fixed.  Every interior tail now carries a COMPLETE predecessor list
 * read off the listing rather than a description of what it does.
 *
 * A third pass then read the two untabulated error-map sites -- and reading
 * them exposed the largest defect in the file.  0x4678c4 decoded to the
 * tabulated 0x4677ac row with its last two columns swapped, which was only
 * possible if one of the two was wrong.  Simulating all seventeen sites showed
 * the TABLE was wrong, at every row, and that SIXTEEN case bodies had been
 * written from it.  All are corrected above.
 *
 * The lesson is not "check error tables".  It is that a defect can be invisible
 * while every row is read the same wrong way, and only becomes visible when a
 * row that was skipped is read by a different method.  The two sites left
 * untabulated were the only reason this was ever caught.
 *
 * WHAT IS STILL NOT PROVEN:
 *
 * - The reconstruction has never been compiled or diffed against retail.  The
 *   loop shapes now mirror retail's entry structure, but "mirrors the control
 *   flow" is not "emits the same instructions", and GCC 3.2.3's scheduling of
 *   the duplicated address registers in state 10.1 is unknown.
 *
 * That is why this still carries `matchable: not yet`.  It is now an accurate
 * map with two unread corners, rather than a map with four coarse regions --
 * but a map is not a match.
 * ---------------------------------------------------------------------------
 * RISKS, for whoever attempts the byte match.
 *
 * - **Every `mcCall_0x13b***` contract is inferred from call sites in this one
 *   function.**  Argument counts are certain; what the arguments mean is not.
 *   `0x13b5a8` and `0x13b6c0` are both `(fd, buf, len)` and are clearly a
 *   read/write pair, but which is which is a guess from context and is
 *   labelled as one.  Nothing here should be promoted to a semantic name until
 *   the base executable is available.
 * - Twelve string operands at 0x2413xx are absent from this image (see the
 *   externs).  The five `strcat` bodies and the four `sprintf` bodies are
 *   transcribed as operands, not as text; the filename construction cannot be
 *   checked.
 * - The cluster's standing rule was "addresses below 0x200000 are in the base
 *   executable".  That is not the boundary.  For string data in this image the
 *   boundary is `.lit`'s start, 0x241b80: 0x243238 and 0x243240 are above it
 *   and read fine, everything at 0x2413xx is below it and is not there.
 * - `saveBufferMeasureChunkList`'s result is used as a length, a count and a
 *   stride (`* 37`) in different places.  The `* 37` at 0x467184 and 0x467fa0
 *   is the same constant the directory walk uses as a record count; noted, not
 *   claimed.
 * - State 5 phase 5 (0x467880) computes its apply source as
 *   `0x22e3e0 + CTX(CX_ASYNC_B)` -- the transfer buffer offset by the number
 *   of bytes just transferred, NOT by a slot index.  `$5` still holds
 *   `CX_ASYNC_B` from 0x46783c because the `lw $5,332($16)` that would have
 *   overwritten it sits on the other side of the branch.  Easy to misread as a
 *   slot-indexed base; it is not one.
 * - `g_saveXferBufA_Metropolis` (0x22e3e0) and `g_saveDirBlock_Metropolis`
 *   (0x22e3e8) are eight bytes apart and used for different things in
 *   different states.  They may be one object; nothing here proves it.
 */
void uiMenuUpdateTransitionState_Metropolis(void)
{
    /* $29+0 is both the filename scratch and, in the directory scan, four
     * found-flag words.  One frame slot, two types. */
    char   name[80];
    int   *found = (int *)name;
    void  *s80, *s84, *s88, *s92;   /* $29+80, +84, +88, +92 */
    int    hit2413bd, hit2413dd;    /* $29+96, $29+100 */
    int    hit2413fd, hit24142d;    /* $23, $30 */
    char  *ent;
    char  *rec;
    int    i, n, total, code, len, a, b;

    /* One outstanding async call is polled per tick and nothing else runs. */
    if (CTX(CX_PENDING) != 0) {
        CTX(CX_PENDING) = (mcCall_0x13b838(1, &CTX(CX_ASYNC_A),
                                           &CTX(CX_ASYNC_B)) == 0);
        return;
    }
    /* Delay slot: CX_PENDING is set on BOTH arms of the range check. */
    if ((unsigned int)CTX(CX_STATE) >= 36) {
        CTX(CX_PENDING) = 1;
        return;
    }
    CTX(CX_PENDING) = 1;

    switch (CTX(CX_STATE)) {

    /* ================= 0: probe the next card slot ==================== */
    case 0:
        if ((unsigned int)CTX(CX_SCAN) >= 2)          /* beqzl, conditional */
            CTX(CX_SCAN) = 0;
        if (mcCall_0x13b958(*(int *)(SLOTP(CTX(CX_SCAN)) + SL_PORT),
                            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_SLOT),
                            (int *)(SLOTP(CTX(CX_SCAN)) + SL_OUT8),
                            (int *)(SLOTP(CTX(CX_SCAN)) + SL_OUT12),
                            (int *)(SLOTP(CTX(CX_SCAN)) + SL_OUT20)) != 0)
            return;
        CTX(CX_STATE) = 1;
        return;

    /* ======= 1: record the probe, then honour a queued request ======== */
    case 1:
        if (CTX(CX_ASYNC_B) != 0) {
            /* Eight stores, eight separate rebuilds of CX_SCAN * 160. */
            *(short *)(SLOTP(CTX(CX_SCAN)) + SL_CODE)   = -4;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_TYPE)     = CTX(CX_ASYNC_B);
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_RESULT)   = -1;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_TOTAL)    = 0;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_M48)      = -1;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_M76)      = -1;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_M104)     = -1;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_M132)     = -1;
            *(int *)(SLOTP(CTX(CX_SCAN)) + SL_HITS)     = 0;
        }
        CTX(CX_SCAN) = CTX(CX_SCAN) + 1;
        if (CTX(CX_QSLOT) < CTX(CX_SCAN) && CTX(CX_QSTATE) >= 0) {
            CTX(CX_STATE) = 2;
            if (CTX(CX_QSLOT) < 0) {
                CTX(CX_ERR) = 10010;
            } else if (*(int *)(SLOTP(CTX(CX_QSLOT)) + SL_TYPE) != 0
                       && CTX(CX_QSTATE) != 24) {
                CTX(CX_ERR) = 10010;
            } else {
                CTX(CX_CUR)   = CTX(CX_QSLOT);
                CTX(CX_STATE) = CTX(CX_QSTATE);
                CTX(CX_ERR)   = 0;
            }
            CTX(CX_QSLOT)  = -1;
            CTX(CX_QSTATE) = -1;
            return;
        }
        CTX(CX_STATE) = (CTX(CX_SCAN) < 2) ? 0 : 2;
        goto Lclear_pending;

    /* ================ 2: idle; re-probe every ten ticks =============== */
    case 2:
        CTX(CX_TICKS) = CTX(CX_TICKS) + 1;
        if (CTX(CX_QSTATE) < 0 && CTX(CX_TICKS) < 11)
            goto Lclear_pending;
        CTX(CX_STATE) = 0;
        CTX(CX_TICKS) = 0;
        CTX(CX_SCAN)  = 0;
        goto Lclear_pending;

    /* ===================== 3..6: delete / unformat ==================== */
    case 3:
        if (CURW(SL_OUT20) != 0)
            goto Lstate_2_from_3;
        if (mcCall_0x13bc30(CURW(SL_PORT), CURW(SL_SLOT)) != 0)
            return;
        CTX(CX_STATE) = 4;
        return;

    case 4:
        if (CTX(CX_ASYNC_B) != 0) {
            CTX(CX_ERR)     = 1;
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
        }
        goto Lreset_all;

    Lstate_2_from_3:
        CTX(CX_ERR)     = 1;
        CTX(CX_ERRSLOT) = CTX(CX_CUR);
        goto Lreset_all;

    case 5:
        if (CURW(SL_OUT20) != 0) {
            CTX(CX_ERR)     = 2;
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            goto Lreset_all;
        }
        if (mcCall_0x13be30(CURW(SL_PORT), CURW(SL_SLOT)) != 0)
            return;
        CTX(CX_STATE) = 6;
        return;

    case 6:
        if (CTX(CX_ASYNC_B) != 0) {
            CTX(CX_ERR)     = 2;
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
        }
        goto Lreset_all;

    /* =================== 7: open the card directory =================== */
    case 7:
        if (mcCall_0x13bad8(CURW(SL_PORT), CURW(SL_SLOT), g_saveStr241390,
                            0, 11, g_saveDirEntries_Metropolis) != 0)
            return;
        CTX(CX_SUB)   = 0;
        CTX(CX_STATE) = 8;
        return;

    /* ============ 8: the directory scan, six-way (table 2) ============ */
    case 8:
        if ((unsigned int)CTX(CX_PHASE) >= 6)
            return;
        switch (CTX(CX_PHASE)) {

        /* ---- 8.0: scan the entries ------------------------------- */
        case 0:
            if (CTX(CX_ASYNC_B) <= 0) {
                CURH(SL_CODE) = -2;
                if (CTX(CX_ASYNC_B) == -2) {
                    CTX(CX_ERR)     = 3;
                    CTX(CX_ERRSLOT) = CTX(CX_CUR);
                    goto Lreset_all;
                }
                if (CTX(CX_ASYNC_B) >= 0) {
                    CURH(SL_CODE) = -2;   /* the SAME value again; see header */
                    goto Lreset_all;
                }
                if (CTX(CX_ASYNC_B) == -4)
                    goto Lreset_all;
                CTX(CX_ERR)     = 4;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
                goto Lreset_all;
            }

            memsetLike(found, 0, 16);
            hit2413bd = 0;
            hit2413dd = 0;
            hit2413fd = 0;
            hit24142d = 0;
            n = 0;
            for (i = 0; i < CTX(CX_ASYNC_B); i++) {
                ent = (char *)g_saveDirEntries_Metropolis + i * 64;

                n += (unsigned int)(*(int *)(ent + 16) + 1023) >> 10;

                if (strcmpLike(ent + 32, g_saveStr2413bd) == 0) hit2413bd = 1;
                if (strcmpLike(ent + 32, g_saveStr2413dd) == 0) hit2413dd = 1;
                if (strcmpLike(ent + 32, g_saveStr2413fd) == 0) hit2413fd = 1;
                if (strcmpLike(ent + 32, g_saveStr24142d) == 0) hit24142d = 1;

                if (strncmpLike(ent + 32, g_saveNamePrefix_Metropolis, 4) != 0)
                    continue;
                if (strncmpLike(ent + 37, g_saveNameSuffix_Metropolis, 4) != 0)
                    continue;
                code = (int)(unsigned char)ent[36] - '0';   /* save<d>.bin */
                if (code >= 0 && code < 4)
                    found[code] = 1;
            }

            total = n + 1 + ((CTX(CX_ASYNC_B) + 1) >> 1);
            if ((unsigned int)(total - 599) < 2
                && CTX(CX_ASYNC_B) == 10
                && hit2413bd && hit2413dd && hit2413fd && hit24142d
                && found[0] && found[1] && found[2] && found[3]) {
                CURW(SL_TOTAL) = 0;
                CURH(SL_CODE)  = -1;
                CTX(CX_PHASE)  = 1;
                goto Lclear_pending;
            }
            CURW(SL_TOTAL) = total;
            CURH(SL_CODE)  = -2;
            goto Lreset_all;

        /* ---- 8.1: open the marker file --------------------------- */
        case 1:
            sprintfLike(name + 16, g_saveStr241438, 0);
            if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name + 16, 1) != 0)
                return;
            CTX(CX_PHASE) = CTX(CX_PHASE) + 1;
            return;

        /* ---- 8.2: check the open result -------------------------- */
        case 2:
            if (CTX(CX_ASYNC_B) >= 0) {
                CTX(CX_FD)    = CTX(CX_ASYNC_B);
                CTX(CX_PHASE) = 3;
                goto Lclear_pending;
            }
            CURH(SL_CODE)   = -2;
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            /* error map #1 */
            if (CTX(CX_ASYNC_B) == -7)      code = 10000;
            else if (CTX(CX_ASYNC_B) == -5) code = 10001;
            else if (CTX(CX_ASYNC_B) == -4) code = 10002;
            else if (CTX(CX_ASYNC_B) == -3) code = 10003;
            else if (CTX(CX_ASYNC_B) == -2) code = 3;
            else                            code = 4;
            CTX(CX_ERR) = code;
            goto Lzero_cur_state;

        /* ---- 8.3: read the eight-byte size header ---------------- */
        case 3:
            CTX(CX_LEN) = 8;
            if (mcCall_0x13b5a8(CTX(CX_FD), CUR() + SL_SIZE_A, 8) != 0)
                return;
            CTX(CX_PHASE) = 4;
            return;

        /* ---- 8.4: compare it against the built chunk lists ------- */
        case 4:
            if (CTX(CX_ASYNC_B) != CTX(CX_LEN)) {
                CURH(SL_CODE)   = -2;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
                if (CTX(CX_ASYNC_B) >= 0) {
                    code = 10006;
                    goto Lclose_publish;
                }
                /* error map #2 -- note there is no -7 arm here */
                if (CTX(CX_ASYNC_B) == -5)      code = 10001;
                else if (CTX(CX_ASYNC_B) == -4) code = 10004;
                else if (CTX(CX_ASYNC_B) == -3) code = 10005;
                else if (CTX(CX_ASYNC_B) == -2) code = 3;
                else                            code = 4;
                CTX(CX_ERR) = code;
                goto Lreset_all;
            }
            CURW(SL_RESULT) = 0;
            if (CURW(SL_SIZE_A)
                != saveBufferMeasureChunkList_Metropolis(
                       g_saveChunkDescA_Metropolis))
                CURW(SL_RESULT) = CURW(SL_RESULT) + 1;
            if (CURW(SL_SIZE_B)
                != saveBufferMeasureChunkList_Metropolis(
                       g_saveChunkDescB_Metropolis))
                CURW(SL_RESULT) = CURW(SL_RESULT) + 1;
            CTX(CX_PENDING) = 0;
            CTX(CX_PHASE)   = 5;
            return;

        /* ---- 8.5: close and hand off to the retry state ---------- */
        case 5:
            if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                return;
            CTX(CX_PENDING) = 0;
            CTX(CX_STATE)   = 21;
            return;
        }
        return;

    /* ============ 9: enter the five-pass write sequence =============== */
    case 9:
        CTX(CX_STATE)  = 10;
        CTX(CX_BLOCKS) = 6;
        CTX(CX_PHASE)  = 0;
        CURH(SL_CODE)  = 0;
        /* falls through into state 10 -- 0x466dc8 runs on to 0x466df4 */

    /* ============ 10: the 26-way pass machine (table 3) =============== */
    case 10:
        if ((unsigned int)CTX(CX_PHASE) >= 26)
            return;
        switch (CTX(CX_PHASE)) {

        /* ---- 10.0: the space check ------------------------------- */
        case 0:
            if (CURW(SL_OUT12) + CURW(SL_TOTAL) < 600) {
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
                CTX(CX_ERR)     = 7;
                CTX(CX_CUR)     = 0;
                CTX(CX_STATE)   = 0;
                goto Lclear_pending;
            }
            CTX(CX_PHASE) = 1;
            goto Lclear_pending;

        /* ---- 10.1: format ---------------------------------------- */
        /* 0x466e70.  `CTX(CX_CUR) * 160` is computed once and then added to the
         * context base TWICE, into two different registers, so that the two
         * argument loads can issue independently:
         *
         *     468e84:  mult  $2,$2,$4      ; CTX(CX_CUR) * 160
         *     468e88:  addu  $3,$16,$2     ; &slot
         *     468e8c:  addu  $2,$2,$16     ; &slot again, other register
         *     468e90:  lw    $5,4($3)      ; SL_SLOT
         *     468e98:  lw    $4,0($2)      ; SL_PORT, in the jal's delay slot
         *
         * One pointer in C, two in retail.  Scheduling, not semantics -- but it
         * is an instruction the byte match has to account for.
         *
         * `$6` is loaded with the name pointer before the call and is the third
         * argument.  0x241378 is one of the twelve literals absent from this
         * image, so it is passed by symbol and never dereferenced here.
         */
        case 1:
            mcCall_0x13b320(CURW(SL_PORT), CURW(SL_SLOT), g_saveStr241378);
            goto Lphase2_if_ok;

        /* ---- 10.2: the format result ----------------------------- */
        /* CORRECTED.  An earlier pass had -2 -> 13 and the default -> 6, which
         * is the two swapped.  This is the delay-slot trap this file warns
         * about elsewhere, walked into here; the listing is unambiguous once
         * the delay slots are honoured, so it is recorded rather than quietly
         * fixed:
         *
         *     466ed0:  beq  $4,$3,0x466ee8    ; result == -3
         *     466ed4:  addiu $2,$0,7          ; DELAY, ordinary branch -> ALWAYS
         *     466ed8:  addiu $2,$0,-2         ; ...so the 7 is dead on fallthrough
         *     466edc:  bne  $4,$2,0x466ee8    ; result != -2
         *     466ee0:  addiu $2,$0,13         ; DELAY -> ALWAYS
         *     466ee4:  addiu $2,$0,6          ; reached only when result == -2
         *     466ee8:  beqz $0,0x4686c4
         *     466eec:  sw   $2,364($5)        ; DELAY: CX_ERR = $2
         *
         * The code that lands in CX_ERR is the one the LAST executed delay slot
         * left in `$2`, not the one written beside the matching comparison.
         */
        case 2:
            if (CTX(CX_ASYNC_B) == 0 || CTX(CX_ASYNC_B) == -4) {
                CTX(CX_PHASE) = 3;
                return;         /* 0x468954: restores only, publishes nothing */
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) == -3)      code = 7;
            else if (CTX(CX_ASYNC_B) == -2) code = 6;
            else                            code = 13;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        /* ---- 10.3: kick the stream transfer ----------------------- */
        case 3:
            levelStreamResolveBackBufferOffset_Metropolis(
                *(int *)(g_saveStreamBlock_Metropolis + 1636) << 11, &s80);
            assetStartAsyncTransfer_Metropolis(
                s80,
                *(int *)(g_saveStreamBlock_Metropolis + 1632)
                    + *(int *)(g_saveStreamBlock_Metropolis + 1612),
                *(int *)(g_saveStreamBlock_Metropolis + 1636));
            CTX(CX_PHASE) = 4;
            goto Lclear_pending;

        /* ---- 10.4: wait for the abort flag to clear --------------- */
        case 4:
            if (g_saveAbortRequest_Metropolis != 0)
                goto Lclear_pending;
            CTX(CX_PHASE) = 5;
            goto Lclear_pending;

        /* ---- 10.{5,9,13,17,22}: build the filename (table 4) ------ */
        case 5:  strcatLike(name, g_saveStr2413a8); goto Lopen_named;
        case 9:  strcatLike(name, g_saveStr2413c8); goto Lopen_named;
        case 13: strcatLike(name, g_saveStr241418); goto Lopen_named;
        case 22: strcatLike(name, g_saveStr2413e8); goto Lopen_named;
        case 17:
            /* The one arm that formats instead of appending. */
            sprintfLike(name, g_saveStr241438, CURH(SL_CODE));
            goto Lopen_named;

        /* ---- 10.{6,10,14,18,23}: choose buffer + length (table 5) - */
        case 6:
        case 10:
        case 14:
        case 18:
        case 23:
            if (CTX(CX_ASYNC_B) < 0) {
                CTX(CX_ERR)     = 10;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
                goto Lclear_state_cur;
            }
            if (CTX(CX_FD) < 0)                 /* bltzl, conditional */
                CTX(CX_FD) = CTX(CX_ASYNC_B);
            levelStreamResolveBackBufferOffset_Metropolis(
                g_saveStreamHandle_Metropolis << 11, &s84);

            switch (CTX(CX_PHASE)) {
            case 6:
                CTX(CX_LEN)    = 964;
                CTX(CX_BLOCKS) = CTX(CX_BLOCKS) + 1;
                CTX(CX_BUF)    = (int)((char *)s84 + *(int *)s84);
                break;
            case 10:
                CTX(CX_LEN)    = *(int *)((char *)s84 + 12);
                CTX(CX_BLOCKS) = CTX(CX_BLOCKS)
                                 + ((CTX(CX_LEN) + 1023) >> 10);
                CTX(CX_BUF)    = (int)((char *)s84
                                       + *(int *)((char *)s84 + 8));
                break;
            case 14:
                len = saveBufferBuildFromChunkList_Metropolis(
                          g_saveXferBufA_Metropolis, 0,
                          g_saveApplyDesc_Metropolis);
                CTX(CX_BUF)    = (int)g_saveXferBufA_Metropolis;
                CTX(CX_LEN)    = len;
                CTX(CX_BLOCKS) = CTX(CX_BLOCKS) + ((len + 1023) >> 10);
                break;
            case 18:
                a = saveBufferMeasureChunkList_Metropolis(
                        g_saveChunkDescA_Metropolis);
                b = saveBufferMeasureChunkList_Metropolis(
                        g_saveChunkDescB_Metropolis);
                a += b * 37;
                CTX(CX_LEN)    = a + 8;
                CTX(CX_BLOCKS) = CTX(CX_BLOCKS) + ((a + 1031) >> 10);
                CTX(CX_BUF)    = (int)((char *)s84
                                       + *(int *)((char *)s84 + 16));
                break;
            case 23:
                CTX(CX_BUF) = (int)g_saveStr24145c;
                CTX(CX_LEN) = (600 - CTX(CX_BLOCKS)) << 10;
                break;
            }
            mcCall_0x13b6c0(CTX(CX_FD), (void *)CTX(CX_BUF), CTX(CX_LEN));
            goto Lbump_phase_if_ok;

        /* ---- 10.{7,11,15,19,24}: check the write, then close ------ */
        case 7:
        case 11:
        case 15:
        case 19:
        case 24:
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                mcCall_0x13b358(CTX(CX_FD));
                goto Lbump_phase_if_ok;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 11;
                goto Lpublish_close_reset;
            }
            /* error map #3 */
            if (CTX(CX_ASYNC_B) == -4)      code = 8;
            else if (CTX(CX_ASYNC_B) == -3) code = 7;
            else if (CTX(CX_ASYNC_B) == -2) code = 6;
            else                            code = 13;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        /* ---- 10.{8,12,16,20}: the close result -------------------- */
        case 8:
        case 12:
        case 16:
        case 20:
            if (CTX(CX_ASYNC_B) == 0) {
                CTX(CX_PHASE) = CTX(CX_PHASE) + 1;
                goto Lclear_pending;
            }
            CTX(CX_ERR)     = 12;
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            CTX(CX_CUR)     = 0;
            CTX(CX_STATE)   = 0;
            goto Lclear_pending;

        /* ---- 10.21: the pass retry ------------------------------- */
        case 21:
            CURH(SL_CODE) = (short)(CURH(SL_CODE) + 1);
            CTX(CX_PHASE) = (CURH(SL_CODE) < 4) ? 17 : CTX(CX_PHASE) + 1;
            goto Lclear_pending;

        /* ---- 10.25: record the two chunk sizes and finish --------- */
        case 25:
            CURW(SL_SIZE_A) = saveBufferMeasureChunkList_Metropolis(
                                  g_saveChunkDescA_Metropolis);
            CURW(SL_SIZE_B) = saveBufferMeasureChunkList_Metropolis(
                                  g_saveChunkDescB_Metropolis);
            CURH(SL_CODE)   = -1;
            CURW(SL_RESULT) = 0;
            goto Lclear_cur_state;
        }
        return;

    /* ============ 11: enter the delete sequence ======================= */
    case 11:
        CTX(CX_STATE) = 12;
        CTX(CX_PHASE) = 0;
        CURH(SL_CODE) = -2;
        /* falls through into state 12 -- 0x46734c runs on to 0x467374 */

    /* ============ 12: the five-way delete machine (table 6) =========== */
    case 12:
        if ((unsigned int)CTX(CX_PHASE) >= 5)
            return;
        switch (CTX(CX_PHASE)) {

        case 0:
            if (mcCall_0x13bad8(CURW(SL_PORT), CURW(SL_SLOT), g_saveStr241390,
                                0, 1, g_saveDirEntries_Metropolis) != 0)
                return;
            CTX(CX_PHASE) = 1;
            return;

        case 1:
            if (CTX(CX_ASYNC_B) == 1) {
                sprintfLike(name, g_saveFmt243248, g_saveStr241378,
                            (char *)g_saveDirEntries_Metropolis + 32);
                mcCall_0x13bd00(CURW(SL_PORT), CURW(SL_SLOT), name);
                goto Lphase2_if_ok;
            }
            if (CTX(CX_ASYNC_B) == 0) {
                CTX(CX_PHASE) = 3;
                goto Lclear_pending;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            /* error map #4 */
            if (CTX(CX_ASYNC_B) == -5)      code = 16;
            else if (CTX(CX_ASYNC_B) == -4) code = 15;
            else if (CTX(CX_ASYNC_B) == -2) code = 14;
            else                            code = 18;
            CTX(CX_ERR) = code;
            goto Lclear_cur_state_pending;

        case 2:
            if (mcCall_0x13bad8(CURW(SL_PORT), CURW(SL_SLOT), g_saveStr241390,
                                1, 1, g_saveDirEntries_Metropolis) != 0)
                return;
            CTX(CX_PHASE) = 1;
            return;

        case 3:
            if (mcCall_0x13bd00(CURW(SL_PORT), CURW(SL_SLOT),
                                g_saveStr241378) != 0)
                return;
            CTX(CX_PHASE) = 4;
            return;

        case 4:
            if (CTX(CX_ASYNC_B) == 0)
                goto Lreset_all;
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            /* error map #5 -- the only one with a -6 arm */
            if (CTX(CX_ASYNC_B) == -6)      code = 17;
            else if (CTX(CX_ASYNC_B) == -5) code = 16;
            else if (CTX(CX_ASYNC_B) == -4) code = 15;
            else if (CTX(CX_ASYNC_B) == -2) code = 14;
            else                            code = 18;
            CTX(CX_ERR) = code;
            goto Lreset_all;
        }
        return;

    /* ============ 13: gate into the read sequence ===================== */
    case 13:
        if (CURH(SL_CODE) < 0) {
            CTX(CX_ERR) = 19;
            goto Lpublish_reset;
        }
        CTX(CX_SUB)   = 0;
        CTX(CX_STATE) = 14;
        CTX(CX_PHASE) = 0;
        /* falls through into state 14 */

    /* ==== 14 and 23: the nine-way read machine (table 7) ============== */
    case 14:
    case 23:
        if ((unsigned int)CTX(CX_PHASE) >= 9)
            return;
        switch (CTX(CX_PHASE)) {

        /* Same format string, different field, chosen by the OUTER state. */
        case 0:
            if (CTX(CX_STATE) == 23)
                sprintfLike(name, g_saveStr241438, CURH(SL_RETRY));
            else
                sprintfLike(name, g_saveStr241438, CURH(SL_CODE));
            mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name, 1);
            goto Lbump_phase_if_ok;

        case 1:
            if (CTX(CX_ASYNC_B) >= 0) {
                CTX(CX_FD)    = CTX(CX_ASYNC_B);
                CTX(CX_PHASE) = 2;
                goto Lclear_pending;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            /* error map #6 */
            if (CTX(CX_ASYNC_B) == -7)      code = 20;
            else if (CTX(CX_ASYNC_B) == -5) code = 21;
            else if (CTX(CX_ASYNC_B) == -4) code = 22;
            else if (CTX(CX_ASYNC_B) == -3) code = 23;
            else if (CTX(CX_ASYNC_B) == -2) code = 24;
            else                            code = 28;
            goto Lpublish_clear_cur_state;

        case 2:
            CTX(CX_LEN) = 8;
            mcCall_0x13b5a8(CTX(CX_FD), CUR() + SL_SIZE_A, 8);
            goto Lphase3_if_ok;

        case 3:
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                CTX(CX_PHASE)   = 4;
                CTX(CX_PENDING) = 0;
                return;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 27;
                goto Lpublish_close_reset;
            }
            /* error map #7 */
            if (CTX(CX_ASYNC_B) == -5)      code = 21;
            else if (CTX(CX_ASYNC_B) == -4) code = 25;
            else if (CTX(CX_ASYNC_B) == -3) code = 26;
            else if (CTX(CX_ASYNC_B) == -2) code = 24;
            else                            code = 28;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        case 4:
            CTX(CX_LEN) = CURW(SL_SIZE_A);
            if (mcCall_0x13b5a8(CTX(CX_FD), g_saveXferBufA_Metropolis,
                                CURW(SL_SIZE_A)) != 0)
                return;
            CTX(CX_PHASE) = 5;
            return;

        case 5:
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                if (CTX(CX_STATE) == 23) {
                    saveBufferCacheProfileSummary_Metropolis(
                        g_saveXferBufA_Metropolis, CTX(CX_CUR),
                        CURH(SL_RETRY));
                    CTX(CX_PHASE) = 8;
                    goto Lclear_pending;
                }
                /* NOT slot-indexed: the source is the buffer offset by the
                 * byte count just transferred.  See RISKS. */
                CURW(SL_RESULT) = saveBufferApplyChangedChunks_Metropolis(
                    g_saveXferBufA_Metropolis,
                    (char *)g_saveXferBufA_Metropolis + CTX(CX_ASYNC_B),
                    0, g_saveChunkDescA_Metropolis);
                CTX(CX_PHASE) = 6;
                goto Lclear_pending;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 27;
                goto Lpublish_close_reset;
            }
            /* error map #8 -- identical shape to #7, identical outputs */
            if (CTX(CX_ASYNC_B) == -5)      code = 21;
            else if (CTX(CX_ASYNC_B) == -4) code = 25;
            else if (CTX(CX_ASYNC_B) == -3) code = 26;
            else if (CTX(CX_ASYNC_B) == -2) code = 24;
            else                            code = 28;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        case 6:
            CTX(CX_LEN) = CURW(SL_SIZE_B);
            mcCall_0x13b5a8(CTX(CX_FD), g_saveXferBufB_Metropolis,
                            CURW(SL_SIZE_B));
            goto Lphase7_if_ok;

        case 7:
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                CURW(SL_RESULT) = CURW(SL_RESULT)
                    + saveBufferApplyChangedChunks_Metropolis(
                          g_saveXferBufB_Metropolis,
                          (char *)g_saveXferBufB_Metropolis + CTX(CX_ASYNC_B),
                          CTX(CX_SUB), g_saveChunkDescB_Metropolis);
                CTX(CX_SUB) = CTX(CX_SUB) + 1;
                CTX(CX_PHASE) = (CTX(CX_SUB) < 37) ? 6 : 8;
                goto Lclear_pending;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 27;
                goto Lpublish_close_reset;
            }
            if (CTX(CX_ASYNC_B) == -5)      code = 21;
            else if (CTX(CX_ASYNC_B) == -4) code = 25;
            else if (CTX(CX_ASYNC_B) == -3) code = 26;
            else if (CTX(CX_ASYNC_B) == -2) code = 24;
            else                            code = 28;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        case 8:
            if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                return;
            if (CTX(CX_STATE) == 23) {
                CTX(CX_PENDING) = 0;
                CTX(CX_STATE)   = 22;
                return;
            }
            sceneResetCachedTransitionSelections_Metropolis();
            if (CURW(SL_RESULT) != 0)
                CTX(CX_ERR) = 28;
            goto Lclear_cur_state;
        }
        return;

    /* ============ 15: gate into the verify sequence =================== */
    case 15:
        if (CURW(SL_RESULT) != 0) {
            CTX(CX_ERR) = 10007;
            goto Lpublish_reset;
        }
        if (CURH(SL_CODE) < 0) {
            CTX(CX_ERR) = 29;
            goto Lpublish_reset;
        }
        CTX(CX_PHASE) = 0;
        CTX(CX_STATE) = 16;
        return;

    /* ============ 16: the eleven-way verify machine (table 8) ========= */
    case 16:
        if ((unsigned int)CTX(CX_PHASE) >= 11)
            return;
        switch (CTX(CX_PHASE)) {

        case 0:
            sprintfLike(name, g_saveStr241438, CURH(SL_CODE));
            if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name, 2) != 0)
                return;
            CTX(CX_PHASE) = 1;
            return;

        case 1:
            if (CTX(CX_ASYNC_B) >= 0) {      /* bgezl, conditional */
                CTX(CX_FD)    = CTX(CX_ASYNC_B);
                CTX(CX_PHASE) = 2;
                goto Lclear_pending;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            /* error map #9 */
            if (CTX(CX_ASYNC_B) == -7)      code = 30;
            else if (CTX(CX_ASYNC_B) == -5) code = 31;
            else if (CTX(CX_ASYNC_B) == -4) code = 32;
            else if (CTX(CX_ASYNC_B) == -3) code = 33;
            else if (CTX(CX_ASYNC_B) == -2) code = 34;
            else                            code = 38;
            goto Lpublish_clear_cur_state;

        case 2:
            mcCall_0x13b418(CTX(CX_FD), 8, 0);
            goto Lphase3_if_ok;

        case 3:
            if (CTX(CX_ASYNC_B) >= 0) {
                CTX(CX_PHASE) = 4;
                return;
            }
            if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                return;
            CTX(CX_PENDING) = 0;
            CTX(CX_ERR)     = 38;
            goto Lclear_state_cur;

        case 4:
            n = saveBufferMeasureChunkList_Metropolis(
                    g_saveChunkDescA_Metropolis);
            if (mcCall_0x13b6c0(CTX(CX_FD), g_saveXferBufA_Metropolis, n) != 0)
                return;
            CTX(CX_PHASE) = 5;
            return;

        case 5:
            if (CTX(CX_ASYNC_B)
                == saveBufferMeasureChunkList_Metropolis(
                       g_saveChunkDescA_Metropolis)) {
                CTX(CX_PHASE) = 6;
                return;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 37;
                goto Lpublish_close_reset;
            }
            /* error map #10 */
            if (CTX(CX_ASYNC_B) == -5)      code = 31;
            else if (CTX(CX_ASYNC_B) == -4) code = 35;
            else if (CTX(CX_ASYNC_B) == -3) code = 36;
            else if (CTX(CX_ASYNC_B) == -2) code = 34;
            else                            code = 38;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        /* Phases 6 and 7 read ctx[40]/ctx[44] off the HEADER, unindexed. */
        case 6:
            if (mcCall_0x13b418(CTX(CX_FD),
                                *(int *)(g_saveCtx_Metropolis + 40)
                                    + CTX(CX_SUB)
                                      * *(int *)(g_saveCtx_Metropolis + 44)
                                    + 8,
                                0) != 0)
                return;
            CTX(CX_PHASE) = 7;
            return;

        case 7:
            if (CTX(CX_ASYNC_B)
                != *(int *)(g_saveCtx_Metropolis + 40)
                       + CTX(CX_SUB) * *(int *)(g_saveCtx_Metropolis + 44)
                       + 8) {
                /* Enters the shared tail ONE INSTRUCTION past the error
                 * store, so nothing is published.  See the header. */
                goto Lclose_reset_silent;
            }
            CTX(CX_PHASE) = 8;
            return;

        case 8:
            n = saveBufferMeasureChunkList_Metropolis(
                    g_saveChunkDescB_Metropolis);
            if (mcCall_0x13b6c0(CTX(CX_FD), g_saveXferBufB_Metropolis, n) != 0)
                return;
            CTX(CX_PHASE) = 9;
            return;

        case 9:
            if (CTX(CX_ASYNC_B)
                == saveBufferMeasureChunkList_Metropolis(
                       g_saveChunkDescB_Metropolis)) {
                CTX(CX_PHASE) = 10;
                return;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 37;
                goto Lpublish_close_reset;
            }
            /* error map #11 -- differs from #10 only in the last two arms */
            if (CTX(CX_ASYNC_B) == -5)      code = 31;
            else if (CTX(CX_ASYNC_B) == -4) code = 35;
            else if (CTX(CX_ASYNC_B) == -3) code = 36;
            else if (CTX(CX_ASYNC_B) == -2) code = 24;
            else                            code = 28;
            CTX(CX_ERR) = code;
            goto Lreset_all;

        case 10:
            if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                return;
            goto Lclear_cur_state;
        }
        return;

    /* ============ 17 and 18: the stream transfers ===================== */
    case 17:
        levelStreamResolveBackBufferOffset_Metropolis(
            *(int *)(g_saveStreamBlock_Metropolis + 1636) << 11, &s88);
        assetStartAsyncTransfer_Metropolis(
            s88,
            *(int *)(g_saveStreamBlock_Metropolis + 1632)
                + *(int *)(g_saveStreamBlock_Metropolis + 1612),
            *(int *)(g_saveStreamBlock_Metropolis + 1636));
        CTX(CX_PHASE) = 18;
        goto Lclear_pending;

    case 18:
        if (g_saveAbortRequest_Metropolis != 0)
            goto Lclear_pending;
        levelStreamResolveBackBufferOffset_Metropolis(
            g_saveStreamHandle_Metropolis << 11, &s92);
        CTX(CX_PHASE) = 19;
        CTX(CX_BUF)   = (int)((char *)s92 + *(int *)((char *)s92 + 16));
        goto Lclear_pending;

    /* ============ 19: gate into the commit sequence =================== */
    case 19:
        if (CURW(SL_RESULT) != 0) {
            CTX(CX_ERR) = 10008;
            goto Lpublish_reset;
        }
        if (CURH(SL_CODE) < 0) {
            CTX(CX_ERR) = 39;
            goto Lpublish_reset;
        }
        CTX(CX_SUB)   = 0;
        CTX(CX_STATE) = 20;
        CTX(CX_PHASE) = 0;
        return;

    /* ==== 20: a four-way chain written as compares, not a table ======= */
    case 20:
        if (CTX(CX_PHASE) == 0) {
            sprintfLike(name, g_saveStr241438, CURH(SL_CODE));
            if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name, 2) != 0)
                return;
            CTX(CX_PHASE) = 1;
            return;
        }
        if (CTX(CX_PHASE) == 1) {
            if (CTX(CX_ASYNC_B) < 0) {
                CTX(CX_ERR)     = 43;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
                goto Lclear_state_cur;
            }
            CTX(CX_FD) = CTX(CX_ASYNC_B);
            a = saveBufferMeasureChunkList_Metropolis(
                    g_saveChunkDescA_Metropolis);
            b = saveBufferMeasureChunkList_Metropolis(
                    g_saveChunkDescB_Metropolis);
            CTX(CX_LEN) = a + b * 37 + 8;
            if (mcCall_0x13b6c0(CTX(CX_FD), (void *)CTX(CX_BUF),
                                CTX(CX_LEN)) != 0)
                return;
            CTX(CX_PHASE) = 2;
            return;
        }
        if (CTX(CX_PHASE) == 2) {
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                    return;
                CTX(CX_PHASE) = 3;
                return;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 11;
                goto Lpublish_close_reset;
            }
            /* error map #12 -- no -5 arm */
            if (CTX(CX_ASYNC_B) == -4)      code = 40;
            else if (CTX(CX_ASYNC_B) == -3) code = 41;
            else if (CTX(CX_ASYNC_B) == -2) code = 42;
            else                            code = 45;
            CTX(CX_ERR) = code;
            goto Lreset_all;
        }
        if (CTX(CX_PHASE) == 3) {
            if (CTX(CX_ASYNC_B) != 0) {
                CTX(CX_ERR)     = 44;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
            }
            goto Lclear_state_cur;
        }
        return;

    /* ============ 21 and 22: the retry pair =========================== */
    case 21:
        CTX(CX_STATE)  = 22;
        CURH(SL_RETRY) = -1;
        CTX(CX_SUB)    = 0;
        return;

    case 22:
        CURH(SL_RETRY) = (short)(CURH(SL_RETRY) + 1);
        if (CURH(SL_RETRY) < 4) {
            CTX(CX_PHASE) = 0;
            CTX(CX_STATE) = 23;
            return;
        }
        goto Lclear_state_cur;

    /* ============ 24..31: the format / directory-walk half ============ */
    case 24:
        CTX(CX_STATE) = 25;
        CTX(CX_PHASE) = 0;
        CURW(SL_HITS) = 1;
        /* falls through into state 25 */

    case 25:
        /* `div` by 5; the `mfhi` remainder at 0x468390 is never read. */
        switch (CTX(CX_PHASE) / 5) {
        case 0:  sprintfLike(name, g_saveFmt243250); break;
        case 1:  sprintfLike(name, g_saveFmt243270); break;
        case 2:  sprintfLike(name, g_saveFmt243290); break;
        default: name[0] = 0; break;
        }
        if (name[0] == 0) {
            CTX(CX_STATE) = 28;
            goto Lclear_pending;
        }
        if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name, 1) != 0)
            return;
        CTX(CX_STATE) = 26;
        return;

    case 26:
        if (CTX(CX_ASYNC_B) >= 0) {
            CTX(CX_STATE) = 25;
            goto Lstep_phase_by_five;
        }
        CTX(CX_FD) = CTX(CX_ASYNC_B);
        if (mcCall_0x13b5a8(CTX(CX_ASYNC_B), g_saveXferBufA_Metropolis,
                            10240) != 0)
            return;
        CTX(CX_STATE) = 27;
        return;

    case 27:
        if (CTX(CX_ASYNC_B) < 10240) {
            CTX(CX_STATE) = 25;
            goto Lstep_phase_by_five;
        }
        if (mcCall_0x13b358(CTX(CX_FD)) != 0)
            return;
        if (saveBufferValidateChecksum_Metropolis(g_saveDirBlock_Metropolis)
            && *(int *)(g_saveDirBlock_Metropolis + 8) != -1) {
            /* Directory walk A, 0x468500.  The loop is shaped to match retail:
             * the type is loaded ONCE before the loop (0x468518) and the back
             * edge re-enters at the TEST (0x468520), not above it, with the
             * next type already loaded by the `bnel`'s delay slot at 0x468588.
             *
             * CORRECTED: the stride operand is the word at `rec + 4`, loaded by
             * the delay slot at 0x468524 -- which is a branch-LIKELY slot, so it
             * runs only on the non-match path, exactly where the stride is
             * needed.  An earlier pass reused the type word here.  The two are
             * different fields and the walk stepped by the wrong amount.
             */
            rec = (char *)g_saveDirBlock_Metropolis + 8;
            n = *(int *)rec;                       /* 0x468518 */
            for (;;) {
                if (n == 10) {
                    /* 0x468530 loads the flag word over the CURSOR register.
                     * Safe only because every path below leaves the loop. */
                    a = *(int *)(g_saveEventFlags_Metropolis + 72);
                    *(int *)(g_saveEventFlags_Metropolis + 72) = a | 0x40;
                    if ((unsigned char)rec[39] == 0)
                        break;
                    *(int *)(g_saveEventFlags_Metropolis + 72) = a | 0x41;
                    /* mtlo/madd: &ctx[28] + CX_CUR*160.  See the header.  This
                     * is reached at most once per call, which is what makes the
                     * loop-invariant `mtlo` seeding correct. */
                    CURW(SL_HITS) = CURW(SL_HITS) + 1;
                    break;
                }
                len = *(int *)(rec + 4);           /* 0x468524, likely slot */
                rec += (((len + 3) < 0 ? (len + 6) : (len + 3)) >> 2 << 2) + 8;
                if (*(int *)rec == -1)             /* 0x468584 not taken */
                    break;
                n = *(int *)rec;                   /* 0x468588, likely slot */
            }
        }
        CTX(CX_PHASE) = CTX(CX_PHASE) + 1;
        CTX(CX_STATE) = 25;
        goto Lclear_pending;

    case 28:
        CTX(CX_STATE) = 29;
        CTX(CX_PHASE) = 0;
        CURW(SL_HITS) = CURW(SL_HITS) + 1;
        /* falls through into state 29 */

    case 29:
        /* Table 9 at 0x39d0a0, selector `CX_PHASE / 5`, five live entries.
         *
         * The `sprintf` argument is exactly `CX_PHASE % 4` under C's
         * truncate-toward-zero rule.  It is spelled out because that is what
         * the sequence at 0x468690 computes, and the shape is worth keeping:
         *
         *     slt   $2,$2,$3     ; $2 = -1, so this is (phase >= 0)
         *     addiu $6,$3,3      ; phase + 3
         *     movn  $6,$3,$2     ; movn writes on NONZERO -> phase if phase >= 0
         *     sra   $6,$6,2 / sll $6,$6,2
         *     subu  $6,$3,$6     ; phase - (that)
         *
         * Index 4 and index >= 5 are NOT the same tail, though both fall into
         * the same `lbu`.  Index 4 (table entry 0x4686b4) stores a NUL into the
         * name buffer and then tests it, so it always resets.  Index >= 5 is
         * the `beqz $3` at 0x468610 jumping to 0x4686b8, which SKIPS that store
         * and tests whatever the buffer already held -- and `$29+0` is shared
         * with the state 8 `found[]` array and every other `sprintf` in this
         * function.  A stale non-empty name therefore sends the out-of-range
         * index down the OPEN path instead of resetting.  Do not merge them.
         */
        n = CTX(CX_PHASE);
        switch (CTX(CX_PHASE) / 5) {
        case 0:  sprintfLike(name, g_saveFmt2432b0, n - ((n + (n > -1 ? 0 : 3)) >> 2 << 2)); break;
        case 1:  sprintfLike(name, g_saveFmt2432d0, n - ((n + (n > -1 ? 0 : 3)) >> 2 << 2)); break;
        case 2:  sprintfLike(name, g_saveFmt2432f0, n - ((n + (n > -1 ? 0 : 3)) >> 2 << 2)); break;
        case 3:  sprintfLike(name, g_saveFmt243310, n - ((n + (n > -1 ? 0 : 3)) >> 2 << 2)); break;
        case 4:  name[0] = 0; break;
        default: break;                      /* index >= 5: buffer NOT cleared */
        }
        if (name[0] == 0)
            goto Lreset_all;
        if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name, 1) != 0)
            return;
        CTX(CX_STATE) = 30;
        return;

    case 30:
        if (CTX(CX_ASYNC_B) >= 0) {
            CTX(CX_STATE) = 29;
            goto Lstep_phase_by_five;
        }
        CTX(CX_FD) = CTX(CX_ASYNC_B);
        if (mcCall_0x13b5a8(CTX(CX_ASYNC_B), g_saveXferBufA_Metropolis,
                            10240) != 0)
            return;
        CTX(CX_STATE) = 31;
        return;

    case 31:
        if (CTX(CX_ASYNC_B) < 10240) {
            CTX(CX_STATE) = 29;
            goto Lstep_phase_by_five;
        }
        if (mcCall_0x13b358(CTX(CX_FD)) != 0)
            return;
        if (saveBufferValidateChecksum_Metropolis(g_saveDirBlock_Metropolis)
            && *(int *)(g_saveDirBlock_Metropolis + 8) != -1) {
            /* Directory walk B, 0x4687c0.  NOT a copy of walk A.  Same loop
             * shape -- type loaded once at 0x4687dc, back edge re-entering the
             * TEST at 0x4687e0 with the next type in the likely slot at
             * 0x468910 -- and the same corrected stride operand at `rec + 4`.
             *
             * It starts at the same `block + 8` as walk A; the extra eight
             * bytes come from `addiu $6,$6,8` INSIDE the match arm (0x4687ec),
             * so every byte offset below is relative to the advanced cursor.
             * It sets 0x80/0x82 and then runs four more byte tests, and it uses
             * plain `mult`/`addu` for `&slot[SL_HITS]` at each of its four
             * increment sites rather than walk A's `mtlo`/`madd`.
             */
            rec = (char *)g_saveDirBlock_Metropolis + 8;
            n = *(int *)rec;                       /* 0x4687dc */
            for (;;) {
                if (n == 10) {
                    rec += 8;                      /* 0x4687ec */
                    a = *(int *)(g_saveEventFlags_Metropolis + 72);
                    *(int *)(g_saveEventFlags_Metropolis + 72) = a | 0x80;
                    if ((unsigned char)rec[41] != 0) {
                        *(int *)(g_saveEventFlags_Metropolis + 72) = a | 0x82;
                        CURW(SL_HITS) = CURW(SL_HITS) + 1;
                    }
                    if ((unsigned char)rec[29] != 0) {
                        *(int *)(g_saveEventFlags_Metropolis + 72) =
                            *(int *)(g_saveEventFlags_Metropolis + 72) | 0x4;
                        CURW(SL_HITS) = CURW(SL_HITS) + 1;
                    }
                    if ((unsigned char)rec[37] != 0) {
                        *(int *)(g_saveEventFlags_Metropolis + 72) =
                            *(int *)(g_saveEventFlags_Metropolis + 72) | 0x8;
                        CURW(SL_HITS) = CURW(SL_HITS) + 1;
                    }
                    if ((unsigned char)rec[45] != 0) {
                        *(int *)(g_saveEventFlags_Metropolis + 72) =
                            *(int *)(g_saveEventFlags_Metropolis + 72) | 0x10;
                        CURW(SL_HITS) = CURW(SL_HITS) + 1;
                    }
                    /* CORRECTED: the `rec[28] == 0` arm used to jump past the
                     * phase increment.  It does not.  0x4688b8 targets 0x468918
                     * and 0x4688e0 targets 0x468914; those are the same two-step
                     * entry into ONE increment block, differing only in whether
                     * `$3` was already loaded by the branch's delay slot.  Every
                     * exit from this walk increments CX_PHASE. */
                    if ((unsigned char)rec[28] != 0) {
                        *(int *)(g_saveEventFlags_Metropolis + 72) =
                            *(int *)(g_saveEventFlags_Metropolis + 72) | 0x20;
                        CURW(SL_HITS) = CURW(SL_HITS) + 1;
                    }
                    break;
                }
                len = *(int *)(rec + 4);           /* 0x4687e4, likely slot */
                rec += (((len + 3) < 0 ? (len + 6) : (len + 3)) >> 2 << 2) + 8;
                if (*(int *)rec == -1)             /* 0x46890c not taken */
                    break;
                n = *(int *)rec;                   /* 0x468910, likely slot */
            }
        }
        CTX(CX_PHASE) = CTX(CX_PHASE) + 1;
        CTX(CX_STATE) = 29;
        goto Lclear_pending;

    /* ============ 32..35: the two apply passes ======================== */
    case 32:
        CTX(CX_STATE) = 33;
        CTX(CX_SUB)   = 0;
        CTX(CX_PHASE) = 0;
        /* falls through into state 33 */

    case 33:
        if (CTX(CX_PHASE) == 0) {
            if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT),
                                g_saveStr241418, 1) != 0)
                return;
            CTX(CX_PHASE) = 1;
            return;
        }
        if (CTX(CX_PHASE) == 1) {
            if (CTX(CX_ASYNC_B) < 0) {
                CTX(CX_ERR) = 46;
                goto Lpublish_clear;
            }
            CTX(CX_FD)  = CTX(CX_ASYNC_B);
            CTX(CX_BUF) = (int)g_saveXferBufA_Metropolis;
            CTX(CX_LEN) = saveBufferMeasureChunkList_Metropolis(
                              g_saveApplyDesc_Metropolis);
            mcCall_0x13b5a8(CTX(CX_FD), (void *)CTX(CX_BUF), CTX(CX_LEN));
            goto Lphase2_if_ok;
        }
        if (CTX(CX_PHASE) == 2) {
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                    return;
                CTX(CX_PHASE) = 3;
                return;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 47;
                goto Lpublish_close_reset;
            }
            /* error map #13 */
            if (CTX(CX_ASYNC_B) == -5)      code = 48;
            else if (CTX(CX_ASYNC_B) == -4) code = 49;
            else if (CTX(CX_ASYNC_B) == -3) code = 50;
            else if (CTX(CX_ASYNC_B) == -2) code = 51;
            else                            code = 52;
            CTX(CX_ERR) = code;
            goto Lreset_all;
        }
        if (CTX(CX_PHASE) == 3) {
            if (CTX(CX_ASYNC_B) != 0) {
                CTX(CX_ERR)     = 53;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
                goto Lreset_all;
            }
            CURW(SL_RESULT) = saveBufferApplyChangedChunks_Metropolis(
                g_saveXferBufA_Metropolis,
                (char *)g_saveXferBufA_Metropolis + CTX(CX_LEN),
                0, g_saveApplyDesc_Metropolis);
            goto Lreset_all;
        }
        return;

    case 34:
        CTX(CX_STATE) = 35;
        CTX(CX_SUB)   = 0;
        CTX(CX_PHASE) = 0;
        /* falls through into state 35 */

    case 35:
        if (CTX(CX_PHASE) == 0) {
            if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT),
                                g_saveStr241418, 2) != 0)
                return;
            CTX(CX_PHASE) = 1;
            return;
        }
        if (CTX(CX_PHASE) == 1) {
            if (CTX(CX_ASYNC_B) < 0) {
                CTX(CX_ERR) = 54;
                goto Lpublish_clear;
            }
            CTX(CX_FD)  = CTX(CX_ASYNC_B);
            CTX(CX_LEN) = saveBufferMeasureChunkList_Metropolis(
                              g_saveApplyDesc_Metropolis) + 8;
            mcCall_0x13b6c0(CTX(CX_FD), (void *)CTX(CX_BUF), CTX(CX_LEN));
            goto Lphase2_if_ok;
        }
        if (CTX(CX_PHASE) == 2) {
            if (CTX(CX_ASYNC_B) == CTX(CX_LEN)) {
                if (mcCall_0x13b358(CTX(CX_FD)) != 0)
                    return;
                CTX(CX_PHASE) = 3;
                return;
            }
            CTX(CX_ERRSLOT) = CTX(CX_CUR);
            if (CTX(CX_ASYNC_B) >= 0) {
                code = 55;
                goto Lpublish_close_reset;
            }
            /* error map #14 -- no -5 arm */
            if (CTX(CX_ASYNC_B) == -4)      code = 56;
            else if (CTX(CX_ASYNC_B) == -3) code = 57;
            else if (CTX(CX_ASYNC_B) == -2) code = 58;
            else                            code = 59;
            CTX(CX_ERR) = code;
            goto Lreset_all;
        }
        if (CTX(CX_PHASE) == 3) {
            if (CTX(CX_ASYNC_B) != 0) {
                CTX(CX_ERR)     = 60;
                CTX(CX_ERRSLOT) = CTX(CX_CUR);
            }
            goto Lclear_state_cur;
        }
        return;
    }
    return;

    /* ====================================================================
     * The shared tails.  These are single blocks with many predecessors in
     * retail, not inlined copies -- writing them once is what the code does.
     * ==================================================================== */

Lclear_pending:                                     /* 0x467e7c / 0x467e80 */
    CTX(CX_PENDING) = 0;
    return;

Lreset_all:                                                    /* 0x4686c4 */
    CTX(CX_PENDING) = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_CUR)     = 0;
    return;

Lclear_cur_state:                                              /* 0x467df0 */
    CTX(CX_CUR)   = 0;
    CTX(CX_STATE) = 0;
    return;

Lclear_state_cur:                                              /* 0x468344 */
    CTX(CX_STATE) = 0;
    CTX(CX_CUR)   = 0;
    return;

Lzero_cur_state:                                               /* 0x467b98 */
    CTX(CX_CUR)     = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_PENDING) = 0;
    return;

Lclear_cur_state_pending:
    CTX(CX_CUR)     = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_PENDING) = 0;
    return;

Lpublish_clear_cur_state:
    CTX(CX_ERR)     = code;
    CTX(CX_CUR)     = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_PENDING) = 0;
    return;

Lpublish_reset:                                                /* 0x467ebc */
    CTX(CX_PENDING) = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_CUR)     = 0;
    return;

Lpublish_clear:                                                /* 0x468338 */
    CTX(CX_ERRSLOT) = CTX(CX_CUR);
    CTX(CX_PENDING) = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_CUR)     = 0;
    return;

Lpublish_close_reset:                                          /* 0x467214 */
    CTX(CX_ERR) = code;
    if (mcCall_0x13b358(CTX(CX_FD)) != 0)
        return;
    CTX(CX_PENDING) = 0;
    goto Lclear_state_cur;

Lclose_publish:
    CTX(CX_ERR) = code;
    if (mcCall_0x13b358(CTX(CX_FD)) != 0)
        return;
    CTX(CX_PENDING) = 0;
    CTX(CX_STATE)   = 0;
    CTX(CX_CUR)     = 0;
    return;

Lclose_reset_silent:                                           /* 0x46721c */
    if (mcCall_0x13b358(CTX(CX_FD)) != 0)
        return;
    CTX(CX_PENDING) = 0;
    goto Lclear_state_cur;

Lbump_phase_if_ok:                                             /* 0x4676bc */
    if (CTX(CX_ASYNC_B) != 0)
        return;
    CTX(CX_PHASE) = CTX(CX_PHASE) + 1;
    return;

Lopen_named:                                                   /* 0x46700c */
    if (mcCall_0x13b1f8(CURW(SL_PORT), CURW(SL_SLOT), name, 515) != 0)
        return;
    CTX(CX_FD)    = -1;
    CTX(CX_PHASE) = CTX(CX_PHASE) + 1;
    return;

Lphase2_if_ok:                                                 /* 0x4682a0 */
    if (CTX(CX_ASYNC_B) != 0)
        return;
    CTX(CX_PHASE) = 2;
    return;

Lphase3_if_ok:                                                 /* 0x4682d4 */
    if (CTX(CX_ASYNC_B) != 0)
        return;
    CTX(CX_PHASE) = 3;
    return;

Lphase7_if_ok:
    if (CTX(CX_ASYNC_B) != 0)
        return;
    CTX(CX_PHASE) = 7;
    return;

Lstep_phase_by_five:                                           /* 0x468758 */
    CTX(CX_PENDING) = 0;
    CTX(CX_PHASE)   = (CTX(CX_PHASE) / 5 + 1) * 5;
    return;
}
