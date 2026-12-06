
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
void func_004878E8(s32 arg0, s64 arg1)
{
  s64 temp_a1;
  unsigned int new_var;
  temp_a1 = ((s64) (arg1 << 0x20)) >> 0x20;
  new_var = temp_a1;
  if (((new_var != 0) && (arg0 != 0)) && ((*((s16 *) (((s8 *) new_var) + 0xA))) == 2))
  {
    *((s16 *) (((s8 *) new_var) + 0xA)) = 3;
  }
}
