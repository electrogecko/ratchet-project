/* Shared types for the UYA Metropolis overlay reconstruction.
 *
 * Provenance is tracked per field, because these come from two sources of very
 * different strength:
 *
 *   [verified] The reconstruction names this field, and the resulting object
 *              compiles to the exact retail instructions. A wrong offset or
 *              width changes the generated code, so the whole-image gate would
 *              reject it. These are proven.
 *
 *   [horizon]  Imported from Horizon-Private-Server/horizon-uya-patch
 *              (libuya/include/moby.h, commit da170e9, MIT licensed), which is
 *              hand-reverse-engineered and explicitly not guaranteed complete or
 *              correct. Nothing here has been exercised by our own build yet.
 *              Treat as a hypothesis, not as fact.
 *
 * Promote a field to [verified] only by making reconstruction source use it by
 * name and confirming the image is still byte-identical. Do not promote one
 * because it looks right.
 *
 * Note what this costs: a field is only verifiable if some reconstructed function
 * actually reads or writes it. Across 237 leaf shelves the only Moby members ever
 * touched are pVar and oClass, so the remaining fields cannot be promoted until
 * non-leaf reconstruction exercises them. Importing types does not verify them;
 * writing code that uses them does.
 *
 * Rules:
 *   - Never invent an offset. An unverified guess here is worse than nothing,
 *     because every shelf inherits it.
 *   - Never reorder or resize an existing field; layout changes alter generated
 *     code and the gate will reject them.
 *   - Keep void * where the pointee is genuinely unknown. Casting at the use
 *     site is honest; inventing a type is not.
 */

#ifndef UYA_OVERLAY_TYPES_H
#define UYA_OVERLAY_TYPES_H

/* Game object, 0x100 bytes.
 *
 * The size is independently corroborated: callers index arrays of these with
 * `base + (index << 8)`, a 256-byte stride, observed in the oClass 0xcbe
 * predicates and their neighbours.
 *
 * pVar points at a per-class instance block whose layout varies by oClass, so it
 * stays void * and each class-specific shelf casts it.
 */
typedef struct Moby {
    float bSphere[4];           /* +0x00  [horizon] bounding sphere            */
    float position[4];          /* +0x10  [horizon]                            */
    char state;                 /* +0x20  [horizon]                            */
    unsigned char group;        /* +0x21  [horizon]                            */
    char mClass;                /* +0x22  [horizon]                            */
    unsigned char opacity;      /* +0x23  [horizon]                            */
    void *pClass;               /* +0x24  [horizon]                            */
    struct Moby *pChain;        /* +0x28  [horizon]                            */
    float scale;                /* +0x2c  [horizon]                            */
    char updateDist;            /* +0x30  [horizon]                            */
    char drawn;                 /* +0x31  [horizon]                            */
    short drawDist;             /* +0x32  [horizon]                            */
    unsigned short modeBits;    /* +0x34  [horizon]                            */
    unsigned short modeBits2;   /* +0x36  [horizon]                            */
    unsigned int lights;        /* +0x38  [horizon]                            */
    unsigned int primaryColor;  /* +0x3c  [horizon]                            */
    char unk_40[0x24];          /* +0x40                                       */
    void *pUpdate;              /* +0x64  [horizon]                            */
    void *pVar;                 /* +0x68  [verified] per-class instance block  */
    char unk_6c[0x2];           /* +0x6c                                       */
    char shadow;                /* +0x6e  [horizon]                            */
    char shadowIndex;           /* +0x6f  [horizon]                            */
    float shadowPlane;          /* +0x70  [horizon]                            */
    float shadowRange;          /* +0x74  [horizon]                            */
    char unk_78[0x6];           /* +0x78                                       */
    short color;                /* +0x7e  [horizon]                            */
    float lSphere[4];           /* +0x80  [horizon]                            */
    void *guberMoby;            /* +0x90  [horizon] struct GuberMoby *         */
    char unk_94[0x14];          /* +0x94                                       */
    char triggers;              /* +0xa8  [horizon]                            */
    char standardDeathCalled;   /* +0xa9  [horizon]                            */
    short oClass;               /* +0xaa  [verified] class id                  */
    char unk_ac[0xc];           /* +0xac                                       */
    struct Moby *pParent;       /* +0xb8  [horizon]                            */
    char unk_bc[0x4];           /* +0xbc                                       */
    float rMtx[12];             /* +0xc0  [horizon] 3x4 rotation matrix        */
    float rotation[4];          /* +0xf0  [horizon]                            */
} Moby;

/* Fail the compile if the layout drifts. A wrong size means an offset above is
 * wrong, and every shelf including this header would silently inherit it. */
typedef char uya_assert_Moby_is_0x100[(sizeof(Moby) == 0x100) ? 1 : -1];

#endif /* UYA_OVERLAY_TYPES_H */
