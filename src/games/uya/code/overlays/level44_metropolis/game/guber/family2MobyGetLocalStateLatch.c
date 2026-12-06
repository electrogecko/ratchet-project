/* shelf-compile-profile: shared */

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
s32 family2MobyGetLocalStateLatch_Metropolis(void *arg0)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg0) + 0x90));
  if (temp_v0 == 0)
  {
    return 0;
  }
  if (temp_v0)
  {
    return (s32) (*((u8 *) (((s8 *) temp_v0) + 0x30)));
  }
  else
  {
    return (s32) (*((u8 *) (((s8 *) temp_v0) + 0x30)));
  }
}
