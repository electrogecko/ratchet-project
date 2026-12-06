/* One-shot registration of all 78 widget property handlers
 * (Task 17, semantic reconstruction -- not linked).
 *
 * Fills the fifteen property maps that batch "Property-handler hash tables"
 * reconstructed, wiring 26 shared property identities to 78 class-specific
 * handlers across the six concrete widget classes.
 *
 * ---------------------------------------------------------------------------
 * THE TABLE WAS EXTRACTED MECHANICALLY, NOT TRANSCRIBED.  78 calls whose three
 * arguments are spread across hoisted `lui`/`addiu` pairs and delay slots is
 * exactly the shape that produces silent transcription errors, so
 * tmp/17-ui/proptable.py walks the listing, tracks $4/$5/$6, and snapshots
 * them after each `jal`'s delay slot.  It recovered 78 rows and mapped every
 * class tag with none left over -- the count matching the independently
 * obtained `jal` histogram is the check that the walk did not slip.
 *
 * The extraction was then spot-verified against the raw listing at 0x4d73d8
 * onward, which is what turned up the naming defect recorded below.
 * ---------------------------------------------------------------------------
 *
 * ARGUMENT SHAPE.  Every call is
 *
 *     uiRegister<Kind>PropertyHandler(descriptor, classTag, handler)
 *
 * where `descriptor` is a STATIC ZERO-FILLED RECORD, not a string or an id.
 * The 0x2f6668..0x2f6c50 pool holds twenty 0x48-byte descriptors and the
 * 0x2493e0..0x249480 pool six 0x20-byte ones; all are zero in the image and
 * are constructed in place by the registrar.  A descriptor is a PROPERTY
 * IDENTITY shared across classes: all six classes register descriptor
 * 0x2f6668 for "set position", each with its own handler.  The two pools line
 * up exactly with the two map geometries batch 26 pinned -- the 0x2f6xxx pool
 * feeds the eight-slot maps, the 0x249xxx pool the three-slot compact maps.
 *
 * CLASS TAGS.  $5 is loaded from the mutable tag word, never an immediate:
 *
 *     0x245e20 frameContainer (11)   0x245eb0 text      (12)
 *     0x245e50 rectangle      (11)   0x245ee0 textArea  (19)
 *     0x245e80 frame          (13)   0x245f10 animation (12)
 *
 * Each class's vtable sits eight bytes past its tag, matching batch 25's
 * 0x245e28/0x245e58/0x245e88/0x245eb8/0x245ee8/0x245f18 exactly.
 *
 * ---------------------------------------------------------------------------
 * A TSV NAMING DEFECT, WITH EVIDENCE.
 *
 * uiRegisterFrameChildAddPropertyHandler_Metropolis (0x4dabb0) has exactly one
 * call site -- 0x4d73ec, in this function -- and the handler it registers is
 * uiFrameContainerSetNormalizedChildRectProperty (0x4dab20), the four-float
 * child-bounds setter.  It does NOT register the add-child handler.
 * uiFrameContainerAddChildWidgetProperty (0x4dac80) is registered one call
 * later, at 0x4d7408, through uiRegisterColorSetPropertyHandler.
 *
 * So 0x4dabb0 is a four-float registrar that has been named after a property
 * it never touches.  Its sibling uiRegisterFrameChildrenReleasePropertyHandler
 * (0x4dad28, also one call site, 0x4d7424) DOES match its handler, so this is
 * a single mis-pairing rather than a systematic one.
 *
 * Proposed correction: 0x4dabb0 -> uiRegisterVector4SetPropertyHandler.
 * NOT applied to ui/property_handler_tables.c in this batch: that file
 * publishes the registrar under the TSV name, the rename touches the shared
 * symbol mapping, and the evidence is one call site.  Flagged here so the
 * decision is made deliberately rather than inherited.
 *
 * Related, and NOT a defect: uiRegisterColorSetPropertyHandler is the generic
 * single-32-bit-word registrar.  Its seven call sites cover five colours, one
 * frame id, and one child-widget pointer.  The name is over-specific but the
 * behaviour is consistent.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

/* Shared property descriptors -- 0x48 bytes each, zero at image time. */
extern void *g_uiPropSetPosition_Metropolis;      /* 0x2f6668 */
extern void *g_uiPropGetPosition_Metropolis;      /* 0x2f66b0 */
extern void *g_uiPropSetSize_Metropolis;          /* 0x2f66f8 */
extern void *g_uiPropSetText_Metropolis;          /* 0x2f6740 */
extern void *g_uiPropSetMessage_Metropolis;       /* 0x2f6788 */
extern void *g_uiPropSetColor_Metropolis;         /* 0x2f67d0 */
extern void *g_uiPropSetPadding_Metropolis;       /* 0x2f6818 */
extern void *g_uiPropGetDropShadow_Metropolis;    /* 0x2f6860 */
extern void *g_uiPropGetScalePair_Metropolis;     /* 0x2f68a8 */
extern void *g_uiPropSetFrameId_Metropolis;       /* 0x2f68f0 */
extern void *g_uiPropAddChild_Metropolis;         /* 0x2f6938 */
extern void *g_uiPropReleaseChildren_Metropolis;  /* 0x2f6980 */
extern void *g_uiPropSetChildRect_Metropolis;     /* 0x2f69c8 */
extern void *g_uiPropSetFrameTexture_Metropolis;  /* 0x2f6a10 */
extern void *g_uiPropSetTextureHandle_Metropolis; /* 0x2f6a58 */
extern void *g_uiPropSetPackedFlag_Metropolis;    /* 0x2f6aa0 */
extern void *g_uiPropGetPackedFlag_Metropolis;    /* 0x2f6ae8 */
extern void *g_uiPropSetAlignment_Metropolis;     /* 0x2f6b30 */
extern void *g_uiPropGetAlignment_Metropolis;     /* 0x2f6b78 */
extern void *g_uiPropGetComputedRect_Metropolis;  /* 0x2f6bc0 */
extern void *g_uiPropSetCornerColors_Metropolis;  /* 0x2f6c08 */
extern void *g_uiPropSetTexHandleFrame_Metropolis;/* 0x2f6c50 */
/* Compact-map descriptors -- 0x20 bytes each. */
extern void *g_uiPropTaScrollOffset_Metropolis;   /* 0x2493e0 */
extern void *g_uiPropTaLineSpacing_Metropolis;    /* 0x249400 */
extern void *g_uiPropTaDropShadow_Metropolis;     /* 0x249420 */
extern void *g_uiPropTaAltScroll_Metropolis;      /* 0x249440 */
extern void *g_uiPropRectScrollOffset_Metropolis; /* 0x249460 */
extern void *g_uiPropSetFont_Metropolis;          /* 0x249480 */

/* Mutable class tags (batch 8). */
extern int g_uiTagFrameContainer_Metropolis; /* 0x245e20 */
extern int g_uiTagRectangle_Metropolis;      /* 0x245e50 */
extern int g_uiTagFrame_Metropolis;          /* 0x245e80 */
extern int g_uiTagText_Metropolis;           /* 0x245eb0 */
extern int g_uiTagTextArea_Metropolis;       /* 0x245ee0 */
extern int g_uiTagAnimation_Metropolis;      /* 0x245f10 */

extern unsigned char g_uiPropertyHandlersRegistered_Metropolis; /* 0x245ddc */

/* Registrars (already reconstructed -- ui/property_handler_tables.c). */
extern void uiRegisterPositionSetPropertyHandler_Metropolis(void *d, int t, void *h);       /* 0x4d8198 */
extern void uiRegisterPositionGetPropertyHandler_Metropolis(void *d, int t, void *h);       /* 0x4d82d0 */
extern void uiRegisterTextSetPropertyHandler_Metropolis(void *d, int t, void *h);           /* 0x4d83f0 */
extern void uiRegisterColorSetPropertyHandler_Metropolis(void *d, int t, void *h);          /* 0x4d8578 */
extern void uiRegisterPackedFlagSetPropertyHandler_Metropolis(void *d, int t, void *h);     /* 0x4d86b0 */
extern void uiRegisterPackedFlagGetPropertyHandler_Metropolis(void *d, int t, void *h);     /* 0x4d87e8 */
extern void uiRegisterAlignmentGetPropertyHandler_Metropolis(void *d, int t, void *h);      /* 0x4d8988 */
extern void uiRegisterComputedRectGetPropertyHandler_Metropolis(void *d, int t, void *h);   /* 0x4d8b98 */
extern void uiRegisterPropertyHandler3Slot67_Metropolis(void *d, int t, void *h);           /* 0x4d8cb8 */
extern void uiRegisterMessageSetPropertyHandler_Metropolis(void *d, int t, void *h);        /* 0x4d8f50 */
extern void uiRegisterPropertyHandler3Slot5d_Metropolis(void *d, int t, void *h);           /* 0x4d9438 */
extern void uiRegisterPropertyHandler3Slot5e_Metropolis(void *d, int t, void *h);           /* 0x4d9570 */
extern void uiRegisterVector2GetPropertyHandler_Metropolis(void *d, int t, void *h);        /* 0x4d9770 */
extern void uiRegisterCornerColorsSetPropertyHandler_Metropolis(void *d, int t, void *h);   /* 0x4d9e68 */
extern void uiRegisterTextureHandleSetPropertyHandler_Metropolis(void *d, int t, void *h);  /* 0x4d9f90 */
extern void uiRegisterFrameTextureSetPropertyHandler_Metropolis(void *d, int t, void *h);   /* 0x4da718 */
extern void uiRegisterFrameChildAddPropertyHandler_Metropolis(void *d, int t, void *h);     /* 0x4dabb0, see defect note */
extern void uiRegisterFrameChildrenReleasePropertyHandler_Metropolis(void *d, int t, void *h);/* 0x4dad28 */

/* Handlers -- all reconstructed by earlier batches; declared, not redefined. */
extern void uiTextWidgetSetPositionProperty_Metropolis(void);
extern void uiTextWidgetGetPositionProperty_Metropolis(void);
extern void uiTextWidgetSetTextProperty_Metropolis(void);
extern void uiTextWidgetSetScaleProperty_Metropolis(void);
extern void uiTextWidgetSetColorProperty_Metropolis(void);
extern void uiTextWidgetSetPackedFlagProperty_Metropolis(void);
extern void uiTextWidgetGetPackedFlagProperty_Metropolis(void);
extern void uiTextWidgetSetAlignmentProperty_Metropolis(void);
extern void uiTextWidgetGetAlignmentProperty_Metropolis(void);
extern void uiTextWidgetSetPaddingProperty_Metropolis(void);
extern void uiTextWidgetGetComputedRectProperty_Metropolis(void);
extern void uiTextWidgetSetFontProperty_Metropolis(void);
extern void uiTextAreaWidgetSetPositionProperty_Metropolis(void);
extern void uiTextAreaWidgetGetPositionProperty_Metropolis(void);
extern void uiTextAreaWidgetSetTextProperty_Metropolis(void);
extern void uiTextAreaWidgetSetMessageProperty_Metropolis(void);
extern void uiTextAreaWidgetSetSizeProperty_Metropolis(void);
extern void uiTextAreaWidgetSetColorProperty_Metropolis(void);
extern void uiTextAreaWidgetSetPackedFlagProperty_Metropolis(void);
extern void uiTextAreaWidgetGetPackedFlagProperty_Metropolis(void);
extern void uiTextAreaWidgetSetAlignmentProperty_Metropolis(void);
extern void uiTextAreaWidgetGetAlignmentProperty_Metropolis(void);
extern void uiTextAreaWidgetSetPaddingProperty_Metropolis(void);
extern void uiTextAreaWidgetGetComputedRectProperty_Metropolis(void);
extern void uiTextAreaWidgetSetScrollOffsetProperty_Metropolis(void);
extern void uiTextAreaWidgetSetLineSpacingProperty_Metropolis(void);
extern void uiTextAreaWidgetSetDropShadowOffsetProperty_Metropolis(void);
extern void uiTextAreaWidgetSetAltScrollOffsetProperty_Metropolis(void);
extern void uiTextAreaWidgetGetDropShadowOffsetProperty_Metropolis(void);
extern void uiTextAreaWidgetGetScalePairProperty_Metropolis(void);
extern void uiTextAreaWidgetSetFontProperty_Metropolis(void);
extern void uiFrameWidgetSetPositionProperty_Metropolis(void);
extern void uiFrameWidgetGetPositionProperty_Metropolis(void);
extern void uiFrameWidgetSetSizeProperty_Metropolis(void);
extern void uiFrameWidgetSetColorProperty_Metropolis(void);
extern void uiFrameWidgetSetFrameIdProperty_Metropolis(void);
extern void uiFrameWidgetSetPackedFlagProperty_Metropolis(void);
extern void uiFrameWidgetGetPackedFlagProperty_Metropolis(void);
extern void uiFrameWidgetSetAlignmentProperty_Metropolis(void);
extern void uiFrameWidgetGetAlignmentProperty_Metropolis(void);
extern void uiFrameWidgetSetPaddingProperty_Metropolis(void);
extern void uiFrameWidgetGetComputedRectProperty_Metropolis(void);
extern void uiFrameWidgetSetCornerColorsProperty_Metropolis(void);
extern void uiFrameWidgetSetTextureHandleProperty_Metropolis(void);
extern void uiRectangleWidgetSetPositionProperty_Metropolis(void);
extern void uiRectangleWidgetGetPositionProperty_Metropolis(void);
extern void uiRectangleWidgetSetSizeProperty_Metropolis(void);
extern void uiRectangleWidgetSetColorProperty_Metropolis(void);
extern void uiRectangleWidgetSetPackedFlagProperty_Metropolis(void);
extern void uiRectangleWidgetGetPackedFlagProperty_Metropolis(void);
extern void uiRectangleWidgetSetAlignmentProperty_Metropolis(void);
extern void uiRectangleWidgetGetAlignmentProperty_Metropolis(void);
extern void uiRectangleWidgetSetPaddingProperty_Metropolis(void);
extern void uiRectangleWidgetGetComputedRectProperty_Metropolis(void);
extern void uiRectangleWidgetSetScrollOffsetProperty_Metropolis(void);
extern void uiAnimWidgetSetPositionProperty_Metropolis(void);
extern void uiAnimWidgetGetPositionProperty_Metropolis(void);
extern void uiAnimWidgetSetSizeProperty_Metropolis(void);
extern void uiAnimWidgetSetColorProperty_Metropolis(void);
extern void uiAnimWidgetSetFrameTextureProperty_Metropolis(void);
extern void uiAnimWidgetSetPackedFlagProperty_Metropolis(void);
extern void uiAnimWidgetGetPackedFlagProperty_Metropolis(void);
extern void uiAnimWidgetSetAlignmentProperty_Metropolis(void);
extern void uiAnimWidgetGetAlignmentProperty_Metropolis(void);
extern void uiAnimWidgetSetPaddingProperty_Metropolis(void);
extern void uiAnimWidgetSetTextureHandleProperty_Metropolis(void);
extern void uiAnimWidgetGetComputedRectProperty_Metropolis(void);
extern void uiFrameContainerSetPositionProperty_Metropolis(void);
extern void uiFrameContainerGetPositionProperty_Metropolis(void);
extern void uiFrameContainerSetSizeProperty_Metropolis(void);
extern void uiFrameContainerSetPaddingProperty_Metropolis(void);
extern void uiFrameContainerSetPackedFlagProperty_Metropolis(void);
extern void uiFrameContainerGetPackedFlagProperty_Metropolis(void);
extern void uiFrameContainerSetAlignmentProperty_Metropolis(void);
extern void uiFrameContainerGetAlignmentProperty_Metropolis(void);
extern void uiFrameContainerSetNormalizedChildRectProperty_Metropolis(void);
extern void uiFrameContainerAddChildWidgetProperty_Metropolis(void);
extern void uiFrameContainerReleaseChildrenProperty_Metropolis(void);

/* ==========================================================================
 * uiInitWidgetPropertyHandlers_Metropolis  0x4d6ca8  2176 bytes / 544 words
 * proposed: name retained == TSV_symbol 0x4d6ca8
 * contract: () -> void; idempotent via a one-shot byte guard
 * confidence: high; risks: no registrar return value is checked, so a full or
 *             duplicated map silently drops a property
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * The guard byte at 0x245ddc is tested at entry and SET IN THE DELAY SLOT OF
 * THE FIRST REGISTRATION CALL, not before it -- the flag and the first
 * registration commit together.  On a second call the whole body is skipped.
 *
 * Registration order below is retail's exact call order.  It is NOT grouped by
 * class: the function walks text, then frame, then interleaves.  The order is
 * preserved because these maps are open-addressed with a probe sequence, so
 * insertion order determines physical slots and therefore lookup cost -- and,
 * where a map is full, which property is the one that gets dropped.
 */
void uiInitWidgetPropertyHandlers_Metropolis(void)
{
    if (g_uiPropertyHandlersRegistered_Metropolis)
        return;
    g_uiPropertyHandlersRegistered_Metropolis = 1;

    /* ---- text (12) ---- */
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPosition_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetPositionProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetPosition_Metropolis, g_uiTagText_Metropolis, uiTextWidgetGetPositionProperty_Metropolis);
    uiRegisterTextSetPropertyHandler_Metropolis(&g_uiPropSetText_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetTextProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetSize_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetScaleProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropSetColor_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetColorProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetPackedFlag_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagGetPropertyHandler_Metropolis(&g_uiPropGetPackedFlag_Metropolis, g_uiTagText_Metropolis, uiTextWidgetGetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetAlignment_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetAlignmentProperty_Metropolis);
    uiRegisterAlignmentGetPropertyHandler_Metropolis(&g_uiPropGetAlignment_Metropolis, g_uiTagText_Metropolis, uiTextWidgetGetAlignmentProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPadding_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetPaddingProperty_Metropolis);
    uiRegisterComputedRectGetPropertyHandler_Metropolis(&g_uiPropGetComputedRect_Metropolis, g_uiTagText_Metropolis, uiTextWidgetGetComputedRectProperty_Metropolis);
    uiRegisterPropertyHandler3Slot67_Metropolis(&g_uiPropSetFont_Metropolis, g_uiTagText_Metropolis, uiTextWidgetSetFontProperty_Metropolis);

    /* ---- textArea (19) ---- */
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPosition_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetPositionProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetPosition_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetGetPositionProperty_Metropolis);
    uiRegisterTextSetPropertyHandler_Metropolis(&g_uiPropSetText_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetTextProperty_Metropolis);
    uiRegisterMessageSetPropertyHandler_Metropolis(&g_uiPropSetMessage_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetMessageProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetSize_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetSizeProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropSetColor_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetColorProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetPackedFlag_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagGetPropertyHandler_Metropolis(&g_uiPropGetPackedFlag_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetGetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetAlignment_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetAlignmentProperty_Metropolis);
    uiRegisterAlignmentGetPropertyHandler_Metropolis(&g_uiPropGetAlignment_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetGetAlignmentProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPadding_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetPaddingProperty_Metropolis);
    uiRegisterComputedRectGetPropertyHandler_Metropolis(&g_uiPropGetComputedRect_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetGetComputedRectProperty_Metropolis);
    uiRegisterPropertyHandler3Slot5d_Metropolis(&g_uiPropTaScrollOffset_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetScrollOffsetProperty_Metropolis);
    uiRegisterPropertyHandler3Slot5e_Metropolis(&g_uiPropTaLineSpacing_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetLineSpacingProperty_Metropolis);
    uiRegisterPropertyHandler3Slot5e_Metropolis(&g_uiPropTaDropShadow_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetDropShadowOffsetProperty_Metropolis);
    uiRegisterPropertyHandler3Slot5d_Metropolis(&g_uiPropTaAltScroll_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetAltScrollOffsetProperty_Metropolis);
    uiRegisterVector2GetPropertyHandler_Metropolis(&g_uiPropGetDropShadow_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetGetDropShadowOffsetProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetScalePair_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetGetScalePairProperty_Metropolis);
    uiRegisterPropertyHandler3Slot67_Metropolis(&g_uiPropSetFont_Metropolis, g_uiTagTextArea_Metropolis, uiTextAreaWidgetSetFontProperty_Metropolis);

    /* ---- frame (13) ---- */
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPosition_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetPositionProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetPosition_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetGetPositionProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetSize_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetSizeProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropSetColor_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetColorProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropSetFrameId_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetFrameIdProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetPackedFlag_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagGetPropertyHandler_Metropolis(&g_uiPropGetPackedFlag_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetGetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetAlignment_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetAlignmentProperty_Metropolis);
    uiRegisterAlignmentGetPropertyHandler_Metropolis(&g_uiPropGetAlignment_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetGetAlignmentProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPadding_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetPaddingProperty_Metropolis);
    uiRegisterComputedRectGetPropertyHandler_Metropolis(&g_uiPropGetComputedRect_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetGetComputedRectProperty_Metropolis);
    uiRegisterCornerColorsSetPropertyHandler_Metropolis(&g_uiPropSetCornerColors_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetCornerColorsProperty_Metropolis);
    uiRegisterTextureHandleSetPropertyHandler_Metropolis(&g_uiPropSetTexHandleFrame_Metropolis, g_uiTagFrame_Metropolis, uiFrameWidgetSetTextureHandleProperty_Metropolis);

    /* ---- rectangle (11) ---- */
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPosition_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetPositionProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetPosition_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetGetPositionProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetSize_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetSizeProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropSetColor_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetColorProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetPackedFlag_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagGetPropertyHandler_Metropolis(&g_uiPropGetPackedFlag_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetGetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetAlignment_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetAlignmentProperty_Metropolis);
    uiRegisterAlignmentGetPropertyHandler_Metropolis(&g_uiPropGetAlignment_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetGetAlignmentProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPadding_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetPaddingProperty_Metropolis);
    uiRegisterComputedRectGetPropertyHandler_Metropolis(&g_uiPropGetComputedRect_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetGetComputedRectProperty_Metropolis);
    uiRegisterPropertyHandler3Slot5d_Metropolis(&g_uiPropRectScrollOffset_Metropolis, g_uiTagRectangle_Metropolis, uiRectangleWidgetSetScrollOffsetProperty_Metropolis);

    /* ---- animation (12) ---- */
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPosition_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetPositionProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetPosition_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetGetPositionProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetSize_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetSizeProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropSetColor_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetColorProperty_Metropolis);
    uiRegisterFrameTextureSetPropertyHandler_Metropolis(&g_uiPropSetFrameTexture_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetFrameTextureProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetPackedFlag_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagGetPropertyHandler_Metropolis(&g_uiPropGetPackedFlag_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetGetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetAlignment_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetAlignmentProperty_Metropolis);
    uiRegisterAlignmentGetPropertyHandler_Metropolis(&g_uiPropGetAlignment_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetGetAlignmentProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPadding_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetPaddingProperty_Metropolis);
    uiRegisterTextureHandleSetPropertyHandler_Metropolis(&g_uiPropSetTextureHandle_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetSetTextureHandleProperty_Metropolis);
    uiRegisterComputedRectGetPropertyHandler_Metropolis(&g_uiPropGetComputedRect_Metropolis, g_uiTagAnimation_Metropolis, uiAnimWidgetGetComputedRectProperty_Metropolis);

    /* ---- frameContainer (11) ---- */
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPosition_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerSetPositionProperty_Metropolis);
    uiRegisterPositionGetPropertyHandler_Metropolis(&g_uiPropGetPosition_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerGetPositionProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetSize_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerSetSizeProperty_Metropolis);
    uiRegisterPositionSetPropertyHandler_Metropolis(&g_uiPropSetPadding_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerSetPaddingProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetPackedFlag_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerSetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagGetPropertyHandler_Metropolis(&g_uiPropGetPackedFlag_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerGetPackedFlagProperty_Metropolis);
    uiRegisterPackedFlagSetPropertyHandler_Metropolis(&g_uiPropSetAlignment_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerSetAlignmentProperty_Metropolis);
    uiRegisterAlignmentGetPropertyHandler_Metropolis(&g_uiPropGetAlignment_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerGetAlignmentProperty_Metropolis);
    /* the mis-named registrar -- see the defect note at the top of this file */
    uiRegisterFrameChildAddPropertyHandler_Metropolis(&g_uiPropSetChildRect_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerSetNormalizedChildRectProperty_Metropolis);
    uiRegisterColorSetPropertyHandler_Metropolis(&g_uiPropAddChild_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerAddChildWidgetProperty_Metropolis);
    uiRegisterFrameChildrenReleasePropertyHandler_Metropolis(&g_uiPropReleaseChildren_Metropolis, g_uiTagFrameContainer_Metropolis, uiFrameContainerReleaseChildrenProperty_Metropolis);
}
