/* Moby spawn-from-source and world state chain (Task 13, semantic reconstruction
 * -- not linked). */
#include "uya_overlay_types.h"

extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *m);

/* mobySpawnInitFromSource  22 instructions
 * contract : (Moby *m, Moby *source) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Initialises a freshly created moby, optionally seeding it from a template.
 *
 * ## The unconditional part runs even with no source
 *
 * +0x30 and the halfword at +0x32 are set to 0xFF and +0x31 to 1 **before** the
 * source is tested. So a sourceless spawn is not a no-op -- it still gets those
 * three fields. horizon names +0x30 `updateDist` and +0x32 `drawDist`, so 0xFF
 * there is the "always update, always draw" extreme rather than a null marker,
 * which is a different reading of the same sentinel byte the animation fields use.
 *
 * ## What a source contributes
 *
 * Position (+0x10) and rotation (+0xf0) as quadwords, the lighting doubleword at
 * +0x38, and a back-pointer at +0xb8. Then bounds and grid are refreshed, because
 * position changed.
 *
 * +0xb8 is the same field mobyResolveDamageSourceKind consults as a second chance
 * when a moby's own class is unlisted -- so a spawned moby inherits its damage kind
 * from the template through this pointer. Two clusters, one field, consistent.
 *
 * The lighting doubleword is copied whole for the **fifth** time across this
 * cluster.
 */
void mobySpawnInitFromSource_Metropolis(Moby *m, Moby *source)
{
    unsigned char *p = (unsigned char *)m;

    p[0x30] = 0xFF;
    *(unsigned short *)(p + 0x32) = 0xFF;
    p[0x31] = 1;

    if (source == 0) {
        return;
    }

    *(Moby **)(p + 0xB8) = source;

    m->position[0] = source->position[0];
    m->position[1] = source->position[1];
    m->position[2] = source->position[2];
    m->position[3] = source->position[3];

    m->rotation[0] = source->rotation[0];
    m->rotation[1] = source->rotation[1];
    m->rotation[2] = source->rotation[2];
    m->rotation[3] = source->rotation[3];

    m->lights = source->lights;
    m->primaryColor = source->primaryColor;

    mobyRefreshTransformBoundsAndGrid_Metropolis(m);
}

extern void mobyRenderUploadFrameBaseMatrix_Metropolis(void *matrix);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

extern unsigned char *g_dmaCursor;            /* 0x249150 */
extern unsigned char *g_mobyWorldChainHead;   /* 0x2485d0 */
extern void *g_mobyFrameBaseMatrix;           /* %gp_rel 0x1d4be0 */

#define DMATAG_NEXT 0x20000000u

/* mobyRenderEmitWorldStateChain  ~60 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Brackets the world GIF state packet with DMA tags, reserving a tag slot up front
 * and back-filling it once the payload's extent is known.
 *
 * ## Reserve-then-backfill, which is why the head is saved first
 *
 * The cursor is captured into a local before anything advances it, and the very
 * last four stores write that saved slot -- pointing it at wherever the cursor
 * ended up. A chain tag cannot be written until its successor's address exists, so
 * the slot is reserved, the payload emitted, and the tag completed afterwards.
 *
 * Getting this wrong is not a compile error: writing the head tag early would point
 * it at the payload's *start* rather than its end, which is a valid tag that
 * describes the wrong length.
 *
 * The same shape appears in mobyRenderFlushOverlayShapeList, which reserves `head`
 * identically. Two functions, one idiom.
 */
void mobyRenderEmitWorldStateChain_Metropolis(void)
{
    unsigned char *head = g_dmaCursor;

    g_dmaCursor = head + 0x10;

    *(unsigned int *)g_mobyWorldChainHead = DMATAG_NEXT;
    *(unsigned char **)(g_mobyWorldChainHead + 0x04) = g_dmaCursor;
    *(unsigned int *)(g_mobyWorldChainHead + 0x08) = 0;
    *(unsigned int *)(g_mobyWorldChainHead + 0x0C) = 0;

    mobyRenderUploadFrameBaseMatrix_Metropolis(g_mobyFrameBaseMatrix);
    gfxEmitWorldGifStatePacket_Metropolis();

    *(unsigned int *)g_dmaCursor = DMATAG_NEXT;
    *(unsigned char **)(g_dmaCursor + 0x04) = g_mobyWorldChainHead + 0x10;
    *(unsigned int *)(g_dmaCursor + 0x08) = 0;
    *(unsigned int *)(g_dmaCursor + 0x0C) = 0;
    g_dmaCursor += 0x10;

    *(unsigned int *)head = DMATAG_NEXT;
    *(unsigned int *)(head + 0x0C) = 0;
    *(unsigned char **)(head + 0x04) = g_dmaCursor;
    *(unsigned int *)(head + 0x08) = 0;
}
