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
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
extern char D_1FE1A0;
s32 soundSetHandlePitch_Metropolis(u32 arg0, s32 arg1)
{
  s8 *new_var;
  if (arg0 < 0x34U)
  {
    new_var = (s8 *) ((arg0 << 7) + (&D_1FE1A0));
    *((s32 *) (new_var + 0xD8)) = arg1;
  }
  return 1;
}
