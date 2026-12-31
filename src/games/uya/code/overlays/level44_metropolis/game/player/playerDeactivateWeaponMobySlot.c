/* shelf-compile-profile: opt_stack_nosched1 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64;
typedef unsigned long u64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif
/*
 * This header contains macros emitted by m2c in "valid syntax" mode,
 * which can be enabled by passing `--valid-syntax` on the command line.
 *
 * In this mode, unhandled types and expressions are emitted as macros so
 * that the output is compilable without human intervention.
 */

#ifndef M2C_MACROS_H
#define M2C_MACROS_H

/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */
#define M2C_BITWISE(type, expr) ((type)(expr))

/* Unaligned reads */
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

/* Unhandled instructions */
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)

#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)

/* Carry/overflow bits from partially-implemented instructions */
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

/* Memcpy patterns */
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

/* Sh2 control register loads/stores */
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)

#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)

#endif


extern int mobyHasOClass18ab_Metropolis(unsigned char *p, void *moby);
extern void mobyVisualCloneDeleteSlots_Metropolis(void *slots);
extern void vaMobyDeleteFunc_Metropolis(void *moby);

M2C_UNK func_00451F10(u8 *);                        /* extern */

void playerDeactivateWeaponMobySlot_Metropolis(u8 *p, s32 slot, s32 arg) {
    M2C_UNK (*temp_v0)(void *, M2C_UNK);
    s32 temp_s3;
    s32 var_a0;
    s32 var_v0;
    s32 var_v1;
    u8 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_v0_2;
    u8 *temp_v1;

    temp_v1 = (slot * 0x50) + p;
    temp_s3 = M2C_FIELD(temp_v1, s32 *, 0x478);
    M2C_FIELD(temp_v1, s32 *, 0x464) = arg;
    if ((M2C_FIELD(temp_v1, s32 *, 0x474) != 3) && (temp_a0 = M2C_FIELD(temp_v1, void **, 0x450), M2C_FIELD(temp_v1, s32 *, 0x474) = 3, (temp_a0 != NULL)) && (temp_v1_2 = M2C_FIELD(temp_a0, u8 *, 0x20), (temp_v1_2 != 0xFE))) {
        if (temp_v1_2 != 0xFD) {
            temp_v0 = M2C_FIELD(temp_a0, M2C_UNK (**)(void *, M2C_UNK), 0x64);
            if (temp_v0 != NULL) {
                temp_v0(temp_a0, 3);
            }
        }
    }
    temp_v0_2 = (slot * 0x50) + p;
    M2C_FIELD(temp_v0_2, s8 *, 0x458) = 0;
    M2C_FIELD(temp_v0_2, s32 *, 0x474) = 0;
    M2C_FIELD(temp_v0_2, s32 *, 0x478) = 0;
    if (M2C_FIELD(p, u8 *, 0x1A14) != 0) {
        if (slot == 0) {
            M2C_FIELD(p, s16 *, 0x1DAC) = 0;
        }
    }
    temp_s0 = (slot * 0x50) + p;
    temp_a1 = M2C_FIELD(temp_s0, void **, 0x450);
    if (temp_a1 != NULL) {
        if (mobyHasOClass18ab_Metropolis(p, temp_a1) != 0) {
            M2C_FIELD(temp_s0, s8 *, 0x46A) = 0;
            mobyVisualCloneDeleteSlots_Metropolis(p + 0x1780);
        }
        vaMobyDeleteFunc_Metropolis(M2C_FIELD(temp_s0, void **, 0x450));
        M2C_FIELD(temp_s0, void **, 0x450) = NULL;
    }
    temp_s0_2 = (slot * 0x50) + p;
    temp_a0_2 = M2C_FIELD(temp_s0_2, void **, 0x454);
    if ((temp_a0_2 != NULL) && (slot != 3)) {
        vaMobyDeleteFunc_Metropolis(temp_a0_2);
        M2C_FIELD(temp_s0_2, void **, 0x454) = NULL;
    }
    if (slot == 0) {
        var_v1 = temp_s3;
        if (var_v1 == -1) {
            var_a0 = -1;
            if (M2C_FIELD(p, s32 *, 0x474) == 2) {
                var_a0 = M2C_FIELD(p, s32 *, 0x478);
            }
            var_v1 = var_a0;
        }
        if ((var_v1 == 6) || (var_v1 == 0xC)) { var_v0 = 1; } else { var_v0 = 0; }
        if (var_v0 != 0) {
            func_00451F10(p + 0xF10);
        } else {
            goto block_29;
        }
    } else {
block_29:
        if (slot == 1) {
            func_00451F10(p + 0xA40);
            func_00451F10(p + 0xAF0);
        }
    }
}
