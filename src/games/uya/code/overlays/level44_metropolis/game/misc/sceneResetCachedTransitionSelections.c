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
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
extern void (*g_levelLoadingFrameCallback_Metropolis)(void);
extern M2C_UNK D_1FC4C0;
void sceneResetCachedTransitionSelections_Metropolis(void)
{
  M2C_UNK *new_var;
  new_var = &D_1FC4C0;
  *((s32 *) 0x240420) = -1;
  *((s32 *) (((s8 *) new_var) + 0x18)) = -1;
  *((s32 *) 0x240450) = -1;
  new_var = &D_1FC4C0;
  *((s32 *) 0x240460) = -1;
  *((s32 *) (((s8 *) new_var) + 0x30)) = -1;
}
