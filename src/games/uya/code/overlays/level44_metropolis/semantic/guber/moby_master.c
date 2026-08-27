/* Guber moby master ownership -- semantic reconstruction (Task 13).
 *
 * SEMANTIC, NOT BYTE-EXACT. Not linked. See .agents/tasks/13_semantic_reconstruction.md.
 *
 * "Master" is the peer authoritative for an object. These functions set the local
 * and host identities, create the root object, and decide whether an incoming
 * master-transfer message should be honoured.
 */

typedef struct GuberMoby {
    char unk_00[0x4];
    int owner;              /* +0x04  -1 when unowned; same field GuberObject
                             *        exposes at +0x04, so GuberMoby extends it */
    char unk_08[0x10];
    void *moby;             /* +0x18  dispatch target for events            */
    char unk_1c[0x18];
    int sessionId;          /* +0x34  compared against a global session id  */
    char unk_38[0xc];
    unsigned char master;   /* +0x44  peer id currently authoritative       */
    char unk_45[0xb];
    unsigned char sequence; /* +0x50  last accepted message sequence        */
} GuberMoby;

extern int   g_localOwnerId;         /* 0x249a74 */
extern int   g_guberHostOwnerId;     /* 0x1de1e0 */
extern void *g_guberMobyRoot;        /* 0x1dac40 */

extern void  guberObjectCreateDeferredMasters_Metropolis(void);
extern void *guberObjectCreateLocal_Metropolis(int family, int owner, int tag);
extern int   guberIsHostInSessionList_Metropolis(int peer);

/* guberObjectSetLocalHostAndCreateDeferredMasters  9 instructions
 * contract : (int localId, int hostId)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : this is the definition site for the two identity globals the rest of
 *            the guber layer reads. guberObjectIsLocallyOwned and
 *            guberEventDispatchExpiredQueued both branch on them, and both were
 *            reconstructed before this function was read -- the names inferred
 *            there from usage are confirmed here by assignment.
 */
void guberObjectSetLocalHostAndCreateDeferredMasters_Metropolis(int localId, int hostId)
{
    g_localOwnerId = localId;
    g_guberHostOwnerId = hostId;
    guberObjectCreateDeferredMasters_Metropolis();
}

/* guberMobyRootCreate  12 instructions
 * contract : ()
 * confidence: high -- every instruction accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : creates family 7 owned by the local peer with tag -2, stores it as
 *            the root, then clears a byte at +0x2c. No null check on the result.
 */
void guberMobyRootCreate_Metropolis(void)
{
    void *root = guberObjectCreateLocal_Metropolis(7, g_localOwnerId, -2);

    g_guberMobyRoot = root;
    *((unsigned char *)root + 0x2C) = 0;
}

/* guberMobyShouldAcceptMasterMessage  ~30 instructions
 * contract : (moby, unsigned char sequence, unsigned char sender) -> int
 * confidence: high -- all branches and the movz accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two independent reasons to accept, and the second is easy to miss.
 *
 * If the sender is not the recorded master, the message is accepted only when the
 * sender is a host in the session list -- and accepting it **rewrites the master
 * in place**. So a message from a non-master can transfer authority, provided the
 * sender is a legitimate host.
 *
 * If the sender IS the master, acceptance is by sequence number, and the
 * comparison handles **wraparound**: a newer sequence is accepted normally, but a
 * sequence at the bottom of the range (<= 0x3F) is also accepted when the stored
 * one is near the top (>= 0xC1). On a byte counter that is a wrap, not a stale
 * message. Reading only the `stored < incoming` test would reject every message
 * for 63 ticks after each wrap.
 *
 * ODDITY: +0x44 is read with `lbu` but written with `sw` -- a byte read against a
 * word write. Recorded rather than normalised; the struct treats it as a byte and
 * the write clears the three bytes above it, which may or may not be intended.
 *
 * This function does not update +0x50. Whoever accepts the message advances the
 * sequence elsewhere.
 */
int guberMobyShouldAcceptMasterMessage_Metropolis(GuberMoby *gm,
                                                  unsigned char sequence,
                                                  unsigned char sender)
{
    int accept = 0;

    if (sender != gm->master) {
        if (guberIsHostInSessionList_Metropolis(sender)) {
            gm->master = sender;
            accept = 1;
        }
        return accept;
    }

    if (gm->sequence < sequence) {
        return 1;
    }
    if (gm->sequence >= 0xC1 && sequence <= 0x3F) {
        return 1;      /* sequence wrapped */
    }
    return 0;
}

extern int   g_guberSessionId;   /* D_1A5E50 + 0x8, i.e. 0x1a5e58 */
extern void  vaCreateMaster_Metropolis(GuberMoby *gm, int arg);
extern void  vaDeleteMaster_Metropolis(GuberMoby *gm);
extern void  guberMobyRootHandleEvent_Metropolis(GuberMoby *gm, void *event);
extern void *vaGetMobyFunctions_Metropolis(void *moby);

/* guberMobyApplyMasterGrant  27 instructions
 * contract : (moby, unsigned char sequence, unsigned char sender)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the sequence is recorded here rather than inside
 *            ShouldAcceptMasterMessage, which only reads it. Grant and Release
 *            are the two writers, so a rejected message never advances it.
 * note     : creating the master is guarded by the session id already differing.
 *            Re-granting within the same session is a no-op, so a duplicated
 *            grant message does not create a second master.
 */
void guberMobyApplyMasterGrant_Metropolis(GuberMoby *gm, unsigned char sequence,
                                          unsigned char sender)
{
    if (!guberMobyShouldAcceptMasterMessage_Metropolis(gm, sequence, sender)) {
        return;
    }
    gm->sequence = sequence;

    if (gm->sessionId != g_guberSessionId) {
        gm->sessionId = g_guberSessionId;
        gm->owner = g_guberSessionId;
        vaCreateMaster_Metropolis(gm, 0);
    }
}

/* guberMobyApplyMasterRelease  26 instructions
 * contract : (moby, unsigned char sequence, unsigned char sender)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the mirror of Grant, and deliberately asymmetric in one place --
 *            the master is deleted only when the session id still matches, but
 *            owner and sessionId are set to -1 **either way**. So a release
 *            arriving after a session change still clears ownership without
 *            destroying a master that now belongs to the newer session.
 * note     : -1 here is the same unowned sentinel guberObjectIsLocallyOwned
 *            tests, which is what ties this structure to GuberObject.
 */
void guberMobyApplyMasterRelease_Metropolis(GuberMoby *gm, unsigned char sequence,
                                            unsigned char sender)
{
    if (!guberMobyShouldAcceptMasterMessage_Metropolis(gm, sequence, sender)) {
        return;
    }
    gm->sequence = sequence;

    if (gm->sessionId == g_guberSessionId) {
        vaDeleteMaster_Metropolis(gm);
    }
    gm->owner = -1;
    gm->sessionId = -1;
}

/* guberMobyHandleEvent  23 instructions
 * contract : (moby, event)
 * confidence: high -- both paths and every delay slot accounted for
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the root object is special-cased to its own handler; everything else
 *            dispatches through the moby's function table.
 * note     : the indirect call reads the table at +0x1c, which is slot 7 of the
 *            nine-slot per-class layout established from lvl.vtbl. The two
 *            findings corroborate: 0x1c / 4 == 7, inside a table of nine.
 */
void guberMobyHandleEvent_Metropolis(GuberMoby *gm, void *event)
{
    void **functions;
    void (*handler)(void *, void *);

    if (gm == (GuberMoby *)g_guberMobyRoot) {
        guberMobyRootHandleEvent_Metropolis(gm, event);
        return;
    }
    functions = (void **)vaGetMobyFunctions_Metropolis(gm->moby);
    handler = (void (*)(void *, void *))functions[0x1C / 4];
    handler(gm->moby, event);
}
