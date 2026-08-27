/* Guber object pool startup (Task 13, semantic reconstruction -- not linked).
 *
 * Separated from object_uid.c because this is startup wiring rather than object
 * lifecycle, and because it is the one function in the cluster that stores to a
 * global this project cannot yet name. See decomp_notes/gp_relative_globals.md.
 */

/* guberObjectPoolsInitAll  21 instructions
 * contract : (void) -> void
 * confidence: medium -- structure is certain, one global is unidentified
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : g_guberUnknown_1DE1E4 is reached %gp_rel and has no symbol. Its
 *            address is trustworthy (gp 0x1DC8B0 + 0x1934, a positive offset
 *            inside gp's reach) but its meaning is not known. Named by address
 *            deliberately: a guessed name here would propagate.
 *
 * Sets two globals to -1, then initialises the master pools followed by families
 * 1 through 7. Family 0 is absent -- guberMasterPoolsInit covers it.
 *
 * The seven family calls are seven *distinct* functions, each passed its own
 * family number as an argument. Both halves being present is odd: if the callee
 * knows which family it is, the argument is redundant, and if it does not, the
 * seven functions would be one. Most likely these are per-family initialisers
 * sharing a signature, named apart by the labelling pass rather than genuinely
 * seven different routines. Left as observed; resolving it means reading them.
 *
 * RESOLVED: they were read. Seven bodies, byte-identical except for two folded
 * constants each -- a storage base and a vtable. So both halves of the oddity are
 * true at once: the bodies really are distinct, and the argument really is needed,
 * because the *tables* are indexed by family while the storage and vtable are baked
 * in. See semantic/guber/object_pool_families.c, which also dumps the seven vtables
 * out of the image; family 7 turns out to be the moby family.
 */
extern int g_guberUnknown_249A70;     /* 0x249a70, adjacent to g_localOwnerId */
extern int g_guberUnknown_1DE1E4;     /* %gp_rel, unnamed -- see task 14      */

extern void guberMasterPoolsInit_Metropolis(void);
extern void guberObjectPoolInitFamily1_Metropolis(int family);
extern void guberObjectPoolInitFamily2_Metropolis(int family);
extern void guberObjectPoolInitFamily3_Metropolis(int family);
extern void guberObjectPoolInitFamily4_Metropolis(int family);
extern void guberObjectPoolInitFamily5_Metropolis(int family);
extern void guberObjectPoolInitFamily6_Metropolis(int family);
extern void guberObjectPoolInitFamily7_Metropolis(int family);

void guberObjectPoolsInitAll_Metropolis(void)
{
    g_guberUnknown_249A70 = -1;
    g_guberUnknown_1DE1E4 = -1;

    guberMasterPoolsInit_Metropolis();
    guberObjectPoolInitFamily1_Metropolis(1);
    guberObjectPoolInitFamily2_Metropolis(2);
    guberObjectPoolInitFamily3_Metropolis(3);
    guberObjectPoolInitFamily4_Metropolis(4);
    guberObjectPoolInitFamily5_Metropolis(5);
    guberObjectPoolInitFamily6_Metropolis(6);
    guberObjectPoolInitFamily7_Metropolis(7);
}

/* guberFamily5InitInstance  13 instructions
 * contract : (void *self) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * CORRECTION: an earlier version of this comment claimed "this is NOT a
 * GuberObject" on the grounds that the base address is nowhere near the guber
 * family arrays. That was wrong. The object stride table at 0x246080 reads 72 for
 * family 5 -- exactly the stride derived below from the modular-inverse constant.
 * It is a family-5 guber object, and 0x33fcb8 is family 5's storage, baked in as a
 * constant the same way the master pool init bakes in its own.
 *
 * The mistake was reasoning from where the data sits rather than from what the
 * data says. Storage lives wherever the linker put it; the stride table is the
 * thing that actually identifies a family.
 *
 * Note the fields written here are all past +0x18, so they are family-5-specific
 * and do NOT correspond to GuberMobyObject's. +0x44 in particular is the last word
 * that fits: family 5's stride is 72 = 0x48.
 *
 * Stores the instance's own index into itself, then clears three fields.
 *
 * The index is computed with the exact-division idiom, not a real divide:
 * multiply the byte delta by 0x38E38E39 -- the modular inverse of 9 mod 2^32,
 * since 9 * 0x38E38E39 == 1 (mod 2^32) -- then shift right by 3. For a delta that
 * is an exact multiple of 72 this yields delta / 72; for anything else it yields
 * nonsense. That the compiler chose it proves both that the stride is 72 = 8 * 9
 * and that the pointer is known to be an element of the array.
 *
 * Worth noting because R5900 `mult rd, rs, rt` writes LO to rd, so this is the
 * low 32 bits of the product -- not the high-word magic-number division a general
 * `/ 72` would compile to.
 */
extern char g_family5Instances[];   /* 0x33fcb8, stride 0x48 */

#define FAMILY5_STRIDE 72

void guberFamily5InitInstance_Metropolis(void *self)
{
    int index = (int)(((char *)self - g_family5Instances) / FAMILY5_STRIDE);

    ((int *)self)[0x44 / 4] = -1;
    ((int *)self)[0x1c / 4] = 0;
    ((int *)self)[0x20 / 4] = 0;
    ((int *)self)[0x18 / 4] = index;
}
