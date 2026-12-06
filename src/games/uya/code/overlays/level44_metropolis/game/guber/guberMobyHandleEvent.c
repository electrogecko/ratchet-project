/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"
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

extern void guberObjectSetLocalHostAndCreateDeferredMasters_Metropolis(int localId, int hostId);
extern void guberMobyRootCreate_Metropolis(void);
extern int guberMobyShouldAcceptMasterMessage_Metropolis(GuberMoby *gm, unsigned char sequence, unsigned char sender);
extern void guberMobyApplyMasterGrant_Metropolis(GuberMoby *gm, unsigned char sequence, unsigned char sender);
extern void guberMobyApplyMasterRelease_Metropolis(GuberMoby *gm, unsigned char sequence, unsigned char sender);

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
