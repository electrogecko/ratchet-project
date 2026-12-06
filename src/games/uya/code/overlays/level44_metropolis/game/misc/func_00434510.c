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
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
extern u8 D_24A040[];
extern void (*g_levelLoadingFrameCallback_Metropolis)(void);
s32 func_00434510(void *arg0)
{
  u8 *new_var;
  new_var = ((*((s32 *) (((s8 *) arg0) + 0x94))) * 0x460) + D_24A040;
  return (*((s32 *) (((s8 *) new_var) + 0x24C))) == 0x1D;
}
