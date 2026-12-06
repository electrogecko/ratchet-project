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
s32 soundHandleOwnedByOwner_Metropolis(s32 arg0, s32 arg1)
{
  u8 temp_a0;
  void *temp_v0;
  if (arg1 >= 0)
  {
    temp_v0 = (arg1 << 7) + (&D_1FE1A0);
    if (((*((s32 *) (((s8 *) temp_v0) + 0xDC))) == arg0) && (((temp_a0 = *((u8 *) (((s8 *) temp_v0) + 0xD0)), (((u32) (temp_a0 - 1)) < 2U) != 0)) || (temp_a0 == 7)))
    {
      return 1;
    }
  }
  return 0;
}
