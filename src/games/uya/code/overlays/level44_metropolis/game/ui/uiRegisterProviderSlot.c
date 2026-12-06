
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
s32 uiRegisterProviderSlot_Metropolis(void *arg0, u32 arg1, s32 *arg2)
{
  int new_var;
  s32 **temp_v1;
  s32 *temp_v0;
  if ((arg1 < 0xCU) && (((temp_v1 = (new_var = (*((s32 *) (((s8 *) arg0) + 4))) + 0x20) + (arg1 * 4), temp_v0 = *temp_v1, temp_v0 == 0)) || (((*temp_v0) ^ 4) != 0)))
  {
    *temp_v1 = arg2;
    return 1;
  }
  return 0;
}
