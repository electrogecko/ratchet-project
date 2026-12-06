/* shelf-compile-profile: opt_stack */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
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


extern int networkReceiveFamily2ObjectPacket_Metropolis(void);
extern int networkReceiveForwarded0cPacket_Metropolis(void);
extern int networkReceiveForwarded68Packet_Metropolis(void);
extern int networkReceiveGuberEventPacket_Metropolis(void);
extern int networkReceiveMobyPVarWordPacket_Metropolis(void);
extern int networkReceivePlayerFeedbackPacket_Metropolis(void);
extern int networkReceivePlayerObjectCompressedPosePacket_Metropolis(void);
extern int networkReceivePlayerObjectState20Packet_Metropolis(void);
extern int networkReceivePlayerState1cPacket_Metropolis(void);
extern int networkReceivePlayerWeaponStatePacket_Metropolis(void);
extern int networkReceiveVehicleWeaponNetEventPacket_Metropolis(void);
extern int vehicleChildReceiveTransformPacket_Metropolis(void);
extern void (*g_levelLoadingFrameCallback_Metropolis)(void);

void networkRegisterPacketHandlers_Metropolis(void) {
    *(s32 (**)())0x240768 = networkReceivePlayerState1cPacket_Metropolis;
    *(s32 (**)())0x24076C = networkReceiveVehicleWeaponNetEventPacket_Metropolis;
    *(s32 (**)())0x240774 = vehicleChildReceiveTransformPacket_Metropolis;
    *(s32 (**)())0x240778 = networkReceiveForwarded0cPacket_Metropolis;
    *(s32 (**)())0x24077C = networkReceiveForwarded68Packet_Metropolis;
    *(s32 (**)())0x240784 = networkReceiveFamily2ObjectPacket_Metropolis;
    *(s32 (**)())0x24078C = networkReceivePlayerObjectCompressedPosePacket_Metropolis;
    *(s32 (**)())0x240790 = networkReceivePlayerObjectState20Packet_Metropolis;
    *(s32 (**)())0x240794 = networkReceiveMobyPVarWordPacket_Metropolis;
    *(s32 (**)())0x2407A0 = networkReceivePlayerWeaponStatePacket_Metropolis;
    *(s32 (**)())0x240798 = networkReceiveGuberEventPacket_Metropolis;
    *(s32 (**)())0x2407A4 = networkReceivePlayerFeedbackPacket_Metropolis;
}
