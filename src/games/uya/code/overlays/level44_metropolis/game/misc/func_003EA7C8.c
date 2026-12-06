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
void func_003EA7C8(void *arg0)
{
  u16 temp_v0_2;
  u8 temp_a1;
  void **temp_v0;
  void *temp_v1;
  temp_v0 = *((void ***) (((s8 *) arg0) + 0x68));
  if ((((temp_v0 != 0) && ((temp_v1 = *temp_v0, temp_v1 != 0))) && ((temp_a1 = *((u8 *) (((s8 *) temp_v1) + 0x20)), temp_a1 != 0xFE))) && (temp_a1 != 0xFD))
  {
    ;
    if ((*((u16 *) (((s8 *) temp_v1) + 0x34))) & 1)
    {
      *((u16 *) (((s8 *) arg0) + 0x34)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0x34))) | 0x41);
      return;
    }
    *((u16 *) (((s8 *) arg0) + 0x34)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0x34))) & 0xFFBE);
  }
}
