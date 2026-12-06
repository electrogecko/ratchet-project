/* Render display backend, GS rectangle, and clear-color configuration (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_renderDisplayBackendMode_Metropolis;                          /* 0x241520 */
extern int g_renderAlternateBackendFlag_Metropolis;                       /* 0x1a5990 */
extern unsigned char *g_renderGsDisplayContext_Metropolis;                /* 0x240588 */
extern int g_renderGsDisplayX_Metropolis;                                 /* 0x2405b0 */
extern int g_renderGsDisplayY_Metropolis;                                 /* 0x2405b4 */
extern int g_renderGsDisplayField17_Metropolis;                           /* 0x2405b8 */
extern int g_renderGsDisplayField1B_Metropolis;                           /* 0x2405bc */
extern int g_renderGsDisplayField20_Metropolis;                           /* 0x2405c0 */
extern int g_renderGsDisplayField2C_Metropolis;                           /* 0x2405c4 */
extern unsigned long long g_renderScreenClearRgbaq_Metropolis;            /* 0x229328 */
extern void func_0x00133100(void);                                        /* 0x133100 */
extern void func_0x001393e8(int a, int b, int c, int d);                  /* 0x1393e8 */

/* renderSelectDisplayBackend  108 bytes / 27 instructions
 * contract : () -> void; resets display service then selects one of three backend argument tuples
 * confidence: high -- reset call, forced mode clear, exact branch, movz selection, and four call lanes are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : external backend tuple meanings remain unnamed
 *
 * A nonzero alternate flag forcibly clears the stored backend mode. Mode zero then calls
 * `(0,1,3,0)` for alternate or `(0,1,2,0)` otherwise. Only a surviving nonzero stored mode uses
 * `(0,0,0x50,1)`.
 */
void renderSelectDisplayBackend_Metropolis(void)
{
    func_0x00133100();
    if (g_renderAlternateBackendFlag_Metropolis != 0)
        g_renderDisplayBackendMode_Metropolis = 0;
    if (g_renderDisplayBackendMode_Metropolis == 0) {
        func_0x001393e8(0, 1,
            g_renderAlternateBackendFlag_Metropolis != 0 ? 3 : 2, 0);
    } else {
        func_0x001393e8(0, 0, 0x50, 1);
    }
}

/* renderCommitGsDisplayRect  104 bytes / 26 instructions
 * contract : () -> void; packs six globals into the GS display word at context +0x18
 * confidence: high -- source addresses, shifts 0/12/23/27/32/44, OR chain, and delay-slot store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : source fields are not masked before packing and may contaminate adjacent lanes
 */
void renderCommitGsDisplayRect_Metropolis(void)
{
    unsigned long long value =
        (unsigned long long)(long long)g_renderGsDisplayX_Metropolis |
        ((unsigned long long)(long long)g_renderGsDisplayY_Metropolis << 12) |
        ((unsigned long long)(long long)g_renderGsDisplayField17_Metropolis << 23) |
        ((unsigned long long)(long long)g_renderGsDisplayField1B_Metropolis << 27) |
        ((unsigned long long)(long long)g_renderGsDisplayField20_Metropolis << 32) |
        ((unsigned long long)(long long)g_renderGsDisplayField2C_Metropolis << 44);
    *(unsigned long long *)(g_renderGsDisplayContext_Metropolis + 0x18) = value;
}

/* renderAdjustGsDisplayOffset  136 bytes / 34 instructions
 * contract : (dx,dy,clamp) -> void; adjusts display offsets, optionally clamps, then commits
 * confidence: high -- add order, clamp bounds, conditional moves, and unconditional commit are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unclamped signed overflow follows retail integer arithmetic
 */
void renderAdjustGsDisplayOffset_Metropolis(int deltaX, int deltaY, int clamp)
{
    g_renderGsDisplayX_Metropolis += deltaX;
    g_renderGsDisplayY_Metropolis += deltaY;
    if (clamp != 0) {
        if (g_renderGsDisplayX_Metropolis < 0)
            g_renderGsDisplayX_Metropolis = 0;
        else if (g_renderGsDisplayX_Metropolis > 3000)
            g_renderGsDisplayX_Metropolis = 3000;
        if (g_renderGsDisplayY_Metropolis < 0)
            g_renderGsDisplayY_Metropolis = 0;
        else if (g_renderGsDisplayY_Metropolis > 450)
            g_renderGsDisplayY_Metropolis = 450;
    }
    renderCommitGsDisplayRect_Metropolis();
}

/* renderSetScreenClearRgb  40 bytes / 10 instructions
 * contract : (red,green,blue) -> void; packs RGB plus bit 31 into a 64-bit clear word
 * confidence: high -- shifts, ORs, constant construction, address, and 64-bit store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : inputs are not byte-masked and can spill/sign-extend across packed lanes
 */
void renderSetScreenClearRgb_Metropolis(int red, int green, int blue)
{
    g_renderScreenClearRgbaq_Metropolis =
        (unsigned long long)(long long)red |
        ((unsigned long long)(long long)green << 8) |
        ((unsigned long long)(long long)blue << 16) |
        0x80000000ULL;
}
