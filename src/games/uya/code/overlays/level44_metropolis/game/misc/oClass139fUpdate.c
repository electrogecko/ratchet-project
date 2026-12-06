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
s32 oClass139fUpdate_Metropolis(void *arg0)
{
  s32 temp_s0;
  temp_s0 = *((s32 *) (((s8 *) arg0) + 0x68));
  if (vaFastDecTimeShort_Metropolis(temp_s0) == 0)
  {
    return vaFastDecTimeShort_Metropolis(temp_s0 + 4);
  }
  if (temp_s0)
  {
    return vaMobyDeleteFunc_Metropolis(arg0);
  }
  else
  {
    return vaMobyDeleteFunc_Metropolis(arg0);
  }
}
