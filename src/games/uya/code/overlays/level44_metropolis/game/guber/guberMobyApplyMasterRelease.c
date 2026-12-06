/* shelf-compile-profile: opt_stack */

#include "uya_overlay_types.h"

typedef struct GuberMoby {
    unsigned char pad0[4];
    int owner;
    unsigned char pad1[0x2C];
    int sessionId;
    unsigned char pad2[0x18];
    unsigned char sequence;
} GuberMoby;

extern int guberMobyShouldAcceptMasterMessage_Metropolis(GuberMoby *gm, unsigned char sequence, unsigned char sender);
extern void vaDeleteMaster_Metropolis(GuberMoby *gm);
extern int g_family2LocalOwnerHost_Metropolis;

void guberMobyApplyMasterRelease_Metropolis(GuberMoby *gm, unsigned char sequence,
                                            unsigned char sender)
{
    if (!guberMobyShouldAcceptMasterMessage_Metropolis(gm, sequence, sender)) {
        return;
    }
    gm->sequence = sequence;

    if (gm->sessionId == g_family2LocalOwnerHost_Metropolis) {
        vaDeleteMaster_Metropolis(gm);
    }
    gm->sessionId = -1;
    gm->owner = -1;
}
