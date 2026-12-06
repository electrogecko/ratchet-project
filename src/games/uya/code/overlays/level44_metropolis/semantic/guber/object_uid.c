/* GuberObject identity and ownership -- semantic reconstruction (Task 13).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * Objects are addressed by a packed 32-bit UID rather than a pointer, and the UID
 * carries a generation counter so a stale reference can be detected after a slot
 * is reused. This is the identity model the whole guber layer rests on.
 *
 *   bits  0-11  slot index within the family      (0xFFF)
 *   bits 12-23  generation, bumped on reuse       (0xFFF000)
 *   bits 24-27  family                            (<< 24)
 *   bits 28-31  caller-supplied tag               (<< 28)
 */

typedef struct GuberObject {
    unsigned int uidWord;      /* +0x00  full UID once live; generation in 12-23 */
    int owner;                 /* +0x04  -1 when unowned                         */
    int state;                 /* +0x08  1 active; 2 or 0 recyclable             */
    struct GuberObject *next;  /* +0x0c  doubly-linked, free list and active list */
    struct GuberObject *prev;  /* +0x10                                          */
    void **functions;          /* +0x14  function table; the same field
                                *        guberEventDispatchToObject reads         */
} GuberObject;

extern unsigned int  g_guberFamilyStride[];   /* D_246080, indexed by family */
extern GuberObject  *g_guberFamilyBase[];     /* D_249500, indexed by family */
extern int           g_localOwnerId;          /* 0x249a74, -1 when unset     */
extern int           g_guberHostOwnerId;      /* 0x1de1e0                    */

/* guberObjectPackUid  46 instructions
 * contract : (int family, int tag, int index) -> unsigned int uid
 * confidence: high -- every branch and both delay slots accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The generation bump is a side effect, not a read: when the addressed slot is
 * free (state 2 or 0) this *increments the stored generation* before packing it.
 * So minting a UID for a recyclable slot invalidates every outstanding reference
 * to the previous occupant. A reader expecting a pure function would miss that.
 *
 * When the slot pointer is null the generation contributes 0, and the UID is
 * still returned rather than an error.
 */
unsigned int guberObjectPackUid_Metropolis(int family, int tag, int index)
{
    GuberObject *slot;
    unsigned int generation = 0;

    slot = (GuberObject *)((char *)g_guberFamilyBase[family]
                           + index * g_guberFamilyStride[family]);

    if (slot != 0) {
        if (slot->state == 2 || slot->state == 0) {
            generation = ((slot->uidWord & 0xFFF000) >> 12) + 1;
            slot->uidWord = (slot->uidWord & 0xFF000FFF)
                          | ((generation << 12) & 0xFFF000);
        }
    }

    return ((unsigned int)family << 24)
         | ((unsigned int)tag << 28)
         | ((unsigned int)index & 0xFFF)
         | ((generation << 12) & 0xFFF000);
}

/* guberObjectIsLocallyOwned  14 instructions
 * contract : (object) -> int
 * confidence: high -- all four exit paths and every delay slot accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ownership is not a simple comparison. Three rules, in order:
 *   - if there is no local id at all, nothing is locally owned
 *   - an object whose owner matches the local id is owned
 *   - an *unowned* object (-1) is owned by whoever is currently host
 *
 * The last rule is the interesting one: unowned objects belong to the host, so
 * the same object is locally owned on one machine and not on another. Reading
 * only the first comparison would give a plausible and wrong answer.
 */
int guberObjectIsLocallyOwned_Metropolis(GuberObject *object)
{
    if (g_localOwnerId == -1) {
        return 0;
    }
    if (object->owner == g_localOwnerId) {
        return 1;
    }
    if (object->owner == -1 && g_guberHostOwnerId == g_localOwnerId) {
        return 1;
    }
    return 0;
}

extern GuberObject *g_guberFamilyActiveHead[];  /* D_2494C0 */
extern GuberObject *g_guberFamilyFreeHead[];    /* D_2494E0 */
extern void vaCreateMaster_Metropolis(GuberObject *o, int arg);

/* guberObjectReserveNextUid  31 instructions
 * contract : (int family, int owner) -> unsigned int uid, 0xFFFFFFFF when the
 *            family's free list is empty
 * confidence: high -- every branch and the movn accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the slot index is not stored anywhere. It is recovered by pointer
 *            arithmetic -- (freeHead - familyBase) / familyStride -- so the free
 *            list doubles as the index source and the three parallel arrays
 *            (base, stride, free head) must stay consistent.
 * note     : an owner of -1 is replaced by the local id, so "unowned" at this
 *            entry point means "mine", which is the opposite of the -1 sentinel's
 *            meaning inside guberObjectIsLocallyOwned. Same value, two meanings,
 *            depending on whether it is being supplied or inspected.
 */
unsigned int guberObjectReserveNextUid_Metropolis(int family, int owner)
{
    GuberObject *freeHead = g_guberFamilyFreeHead[family];
    int resolvedOwner = (owner != -1) ? owner : g_localOwnerId;
    int index;

    if (freeHead == 0) {
        return 0xFFFFFFFF;
    }
    index = (int)(((char *)freeHead - (char *)g_guberFamilyBase[family])
                  / g_guberFamilyStride[family]);

    return guberObjectPackUid_Metropolis(family, resolvedOwner, index);
}

/* guberObjectCreateFromUID  51 instructions
 * contract : (unsigned int uid, int owner) -> GuberObject *, null when the
 *            family's free list is empty
 * confidence: high -- both list splices, the indirect call and every delay slot
 *            accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The family is extracted as (uid >> 22) & 0x3C, which is the family from bits
 * 24-27 pre-scaled by 4 -- the code indexes the parallel arrays by byte offset
 * rather than by element. Worth preserving as a note: it is the same family field
 * PackUid writes, just never materialised as a number.
 *
 * Moves the object from the free list to the family's active list, both doubly
 * linked through +0x0c/+0x10, marks it active, records uid and owner, then calls
 * the object's own initialiser through its function table at +0x14.
 *
 * A master is created only when there is a local id AND the object is owned by
 * it. Note the argument is 1 here where guberMobyApplyMasterGrant passes 0 --
 * creation and grant are distinguished at the callee.
 */
GuberObject *guberObjectCreateFromUID_Metropolis(unsigned int uid, int owner)
{
    int family = (int)((uid >> 24) & 0xF);
    GuberObject *o = g_guberFamilyFreeHead[family];
    GuberObject *oldHead;
    void (*init)(GuberObject *);

    if (o == 0) {
        return 0;
    }

    g_guberFamilyFreeHead[family] = o->next;
    if (o->next != 0) {
        o->next->prev = 0;
    }
    o->prev = 0;

    oldHead = g_guberFamilyActiveHead[family];
    o->next = oldHead;
    if (oldHead != 0) {
        oldHead->prev = o;
    }
    g_guberFamilyActiveHead[family] = o;

    o->state = 1;
    o->uidWord = uid;
    o->owner = owner;

    init = (void (*)(GuberObject *))o->functions[0x08 / 4];
    init(o);

    if (g_localOwnerId != -1 && owner == g_localOwnerId) {
        vaCreateMaster_Metropolis(o, 1);
    }
    return o;
}

/* Family count. The dispatch loop runs 0..7, but guberObjectPoolsInitAll only
 * initialises 1..7 -- family 0 is set up by guberMasterPoolsInit instead. The
 * dispatch loop still visits family 0, so its list head must be valid; it is
 * simply populated by a different path. */
#define GUBER_FAMILY_COUNT 8

/* guberObjectDispatchActiveCallbacks  30 instructions
 * contract : (void) -> void
 * confidence: high -- the loop structure and both indirect loads are unambiguous
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks every family's active list and calls each object's per-frame callback
 * through its function table.
 *
 * The one detail that matters: `next` is loaded in the jalr's delay slot, so it
 * is read *before* the callback runs. That is deliberate -- a callback is free to
 * unlink or free its own object, and caching next first is what makes that safe.
 * A reconstruction that read o->next after the call would be a use-after-free.
 * Written below in the order retail evaluates it.
 */
void guberObjectDispatchActiveCallbacks_Metropolis(void)
{
    int family;

    for (family = 0; family < GUBER_FAMILY_COUNT; family++) {
        GuberObject *o = g_guberFamilyActiveHead[family];

        while (o != 0) {
            void (*tick)(GuberObject *) =
                (void (*)(GuberObject *))o->functions[0x0c / 4];
            GuberObject *next = o->next;   /* read before the call, not after */

            tick(o);
            o = next;
        }
    }
}
