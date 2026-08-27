/* Property-handler open-addressing tables (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct UiPropertyTableHeader {
    unsigned int reserved;
    unsigned int count;
    unsigned int words[16];
} UiPropertyTableHeader;

static void *uiFindHandler8_Metropolis(void *raw,unsigned int tag,unsigned int tombstone)
{
    unsigned char *table=(unsigned char *)raw;
    unsigned int probe;
    for (probe=0;probe<8;probe++) {
        unsigned int slot=((tag&7)+(tag%7)*probe+probe)&7;
        unsigned int *entry=(unsigned int *)(table+8+slot*8);
        if (entry[1]==0) return 0;
        if (entry[0]==tag && entry[1]!=tombstone) return (void *)entry[1];
    }
    return 0;
}

static int uiRegisterHandler8_Metropolis(void *raw,unsigned int tag,void *handler,unsigned int tombstone)
{
    unsigned char *table=(unsigned char *)raw;
    unsigned int probe;
    if (*(unsigned int *)(table+4)>=8 || uiFindHandler8_Metropolis(raw,tag,tombstone)!=0) return 0;
    for (probe=0;probe<8;probe++) {
        unsigned int slot=((tag&7)+(tag%7)*probe+probe)&7;
        unsigned int *entry=(unsigned int *)(table+8+slot*8);
        if (entry[1]==0 || entry[1]==tombstone) {
            entry[1]=(unsigned int)handler;
            entry[0]=tag;
            ++*(unsigned int *)(table+4);
            return 1;
        }
    }
    return 0;
}

static void *uiFindHandler3_Metropolis(void *raw,unsigned int tag,unsigned int tombstone)
{
    unsigned char *table=(unsigned char *)raw;
    unsigned int probe,offset=0;
    for (probe=0;probe<3;probe++) {
        unsigned int slot=((tag%3)+offset)%3;
        unsigned int *entry=(unsigned int *)(table+8+slot*8);
        if (entry[1]==0) return 0;
        if (entry[0]==tag && entry[1]!=tombstone) return (void *)entry[1];
        offset+=(tag&1)+1;
    }
    return 0;
}

static int uiRegisterHandler3_Metropolis(void *raw,unsigned int tag,void *handler,unsigned int tombstone)
{
    unsigned char *table=(unsigned char *)raw;
    unsigned int probe,offset=0;
    if (*(unsigned int *)(table+4)>=3 || uiFindHandler3_Metropolis(raw,tag,tombstone)!=0) return 0;
    for (probe=0;probe<3;probe++) {
        unsigned int slot=((tag%3)+offset)%3;
        unsigned int *entry=(unsigned int *)(table+8+slot*8);
        if (entry[1]==0 || entry[1]==tombstone) {
            entry[1]=(unsigned int)handler;
            entry[0]=tag;
            ++*(unsigned int *)(table+4);
            return 1;
        }
        offset+=(tag&1)+1;
    }
    return 0;
}

/* Every lookup below has the same contract: probe an eight-slot table until an empty handler,
 * matching non-tombstone key, or eight attempts.  confidence: high.  risks: table is unchecked.
 * Evidence is retail's `((tag&7)+(tag%7)*probe+probe)&7` sequence and distinct tombstone literal.
 */
/* proposed: uiPropertyTableFindOrInsertPositionSetHandler == TSV_symbol 0x4d7548; tombstone 0x249a5b. */
void *uiPropertyTableFindOrInsertPositionSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a5b); }
/* proposed: uiPropertyTableFindOrInsertPositionGetHandler == TSV_symbol 0x4d75c8; tombstone 0x249a5c. */
void *uiPropertyTableFindOrInsertPositionGetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a5c); }
/* proposed: uiPropertyTableFindOrInsertTextureHandleSetHandler == TSV_symbol 0x4d7758; tombstone 0x249a5f. */
void *uiPropertyTableFindOrInsertTextureHandleSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a5f); }
/* proposed: uiPropertyTableFindOrInsertPackedFlagSetHandler == TSV_symbol 0x4d77d8; tombstone 0x249a60. */
void *uiPropertyTableFindOrInsertPackedFlagSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a60); }
/* proposed: uiPropertyTableFindOrInsertPackedFlagGetHandler == TSV_symbol 0x4d7858; tombstone 0x249a61. */
void *uiPropertyTableFindOrInsertPackedFlagGetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a61); }
/* proposed: uiPropertyTableFindOrInsertAlignmentGetHandler == TSV_symbol 0x4d78d8; tombstone 0x249a62. */
void *uiPropertyTableFindOrInsertAlignmentGetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a62); }
/* proposed: uiPropertyTableFindOrInsertComputedRectGetHandler == TSV_symbol 0x4d7958; tombstone 0x249a63. */
void *uiPropertyTableFindOrInsertComputedRectGetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a63); }
/* proposed: uiPropertyTableFindOrInsertTextSetHandler == TSV_symbol 0x4d79d8; tombstone 0x249a64. */
void *uiPropertyTableFindOrInsertTextSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a64); }
/* proposed: uiPropertyTableFindOrInsertMessageSetHandler == TSV_symbol 0x4d7a58; tombstone 0x249a65. */
void *uiPropertyTableFindOrInsertMessageSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a65); }
/* proposed: uiPropertyTableFindOrInsertColorSetHandler == TSV_symbol 0x4d7ad8; tombstone 0x249a66. */
void *uiPropertyTableFindOrInsertColorSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a66); }
/* proposed: uiPropertyTableFindOrInsertCornerColorsSetHandler == TSV_symbol 0x4d7be0; tombstone 0x249a68. */
void *uiPropertyTableFindOrInsertCornerColorsSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a68); }
/* proposed: uiPropertyTableFindOrInsertFrameTextureSetHandler == TSV_symbol 0x4d7c60; tombstone 0x249a69. */
void *uiPropertyTableFindOrInsertFrameTextureSetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a69); }
/* proposed: uiPropertyTableFindOrInsertFrameChildAddHandler == TSV_symbol 0x4d7ce0; tombstone 0x249a6a. */
void *uiPropertyTableFindOrInsertFrameChildAddHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a6a); }
/* proposed: uiPropertyTableFindOrInsertVector2GetHandler == TSV_symbol 0x4d7d60; tombstone 0x249a6b. */
void *uiPropertyTableFindOrInsertVector2GetHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a6b); }
/* proposed: uiPropertyTableFindOrInsertFrameChildrenReleaseHandler == TSV_symbol 0x4d7de0; tombstone 0x249a6c. */
void *uiPropertyTableFindOrInsertFrameChildrenReleaseHandler_Metropolis(void *t,unsigned int k) { return uiFindHandler8_Metropolis(t,k,0x249a6c); }

/* Three-slot variants use `(tag%3+offset)%3`, advancing offset by `(tag&1)+1`.
 * proposed/evidence addresses and their unique tombstones follow.
 */
/* proposed: uiFindPropertyHandler3Slot5d == TSV_symbol 0x4d7648; tombstone 0x249a5d. */
void *uiFindPropertyHandler3Slot5d_Metropolis(void *t,unsigned int k) { return uiFindHandler3_Metropolis(t,k,0x249a5d); }
/* proposed: uiFindPropertyHandler3Slot5e == TSV_symbol 0x4d76d0; tombstone 0x249a5e. */
void *uiFindPropertyHandler3Slot5e_Metropolis(void *t,unsigned int k) { return uiFindHandler3_Metropolis(t,k,0x249a5e); }
/* proposed: uiFindPropertyHandler3Slot67 == TSV_symbol 0x4d7b58; tombstone 0x249a67. */
void *uiFindPropertyHandler3Slot67_Metropolis(void *t,unsigned int k) { return uiFindHandler3_Metropolis(t,k,0x249a67); }

/* Every register adapter rejects full tables and duplicate live keys, reuses empty/tombstone
 * entries, writes handler before key, increments count, and returns true. confidence: high.
 */
/* proposed: uiRegisterPositionSetPropertyHandler == TSV_symbol 0x4d8198. */
int uiRegisterPositionSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a5b); }
/* proposed: uiRegisterPositionGetPropertyHandler == TSV_symbol 0x4d82d0. */
int uiRegisterPositionGetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a5c); }
/* proposed: uiRegisterTextSetPropertyHandler == TSV_symbol 0x4d83f0. */
int uiRegisterTextSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a64); }
/* proposed: uiRegisterColorSetPropertyHandler == TSV_symbol 0x4d8578. */
int uiRegisterColorSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a66); }
/* proposed: uiRegisterPackedFlagSetPropertyHandler == TSV_symbol 0x4d86b0. */
int uiRegisterPackedFlagSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a60); }
/* proposed: uiRegisterPackedFlagGetPropertyHandler == TSV_symbol 0x4d87e8. */
int uiRegisterPackedFlagGetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a61); }
/* proposed: uiRegisterAlignmentGetPropertyHandler == TSV_symbol 0x4d8988. */
int uiRegisterAlignmentGetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a62); }
/* proposed: uiRegisterComputedRectGetPropertyHandler == TSV_symbol 0x4d8b98. */
int uiRegisterComputedRectGetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a63); }
/* proposed: uiRegisterPropertyHandler3Slot67 == TSV_symbol 0x4d8cb8. */
int uiRegisterPropertyHandler3Slot67_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler3_Metropolis(t,k,h,0x249a67); }
/* proposed: uiRegisterMessageSetPropertyHandler == TSV_symbol 0x4d8f50. */
int uiRegisterMessageSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a65); }
/* proposed: uiRegisterPropertyHandler3Slot5d == TSV_symbol 0x4d9438. */
int uiRegisterPropertyHandler3Slot5d_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler3_Metropolis(t,k,h,0x249a5d); }
/* proposed: uiRegisterPropertyHandler3Slot5e == TSV_symbol 0x4d9570. */
int uiRegisterPropertyHandler3Slot5e_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler3_Metropolis(t,k,h,0x249a5e); }
/* proposed: uiRegisterVector2GetPropertyHandler == TSV_symbol 0x4d9770. */
int uiRegisterVector2GetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a6b); }
/* proposed: uiRegisterCornerColorsSetPropertyHandler == TSV_symbol 0x4d9e68. */
int uiRegisterCornerColorsSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a68); }
/* proposed: uiRegisterTextureHandleSetPropertyHandler == TSV_symbol 0x4d9f90. */
int uiRegisterTextureHandleSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a5f); }
/* proposed: uiRegisterFrameTextureSetPropertyHandler == TSV_symbol 0x4da718. */
int uiRegisterFrameTextureSetPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a69); }
/* proposed: uiRegisterFrameChildAddPropertyHandler == TSV_symbol 0x4dabb0. */
int uiRegisterFrameChildAddPropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a6a); }
/* proposed: uiRegisterFrameChildrenReleasePropertyHandler == TSV_symbol 0x4dad28. */
int uiRegisterFrameChildrenReleasePropertyHandler_Metropolis(void *t,unsigned int k,void *h) { return uiRegisterHandler8_Metropolis(t,k,h,0x249a6c); }
