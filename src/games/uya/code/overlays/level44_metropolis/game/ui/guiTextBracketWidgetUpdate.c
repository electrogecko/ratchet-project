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
s32 guiTextBracketWidgetUpdate_Metropolis(void *arg0)
{
  f32 *var_v0;
  s32 temp_v1;
  var_v0 = *((f32 **) (((s8 *) arg0) + 4));
  if ((*var_v0) != 0.0f)
  {
    temp_v1 = *((s32 *) (((s8 *) arg0) + 0x1A8));
    switch (temp_v1)
    {
      case 0:
        guiTextBracketWidgetUpdateFadeLayout_Metropolis(arg0);
        break;

      case 2:
        guiTextBracketWidgetUpdateState2Noop_Metropolis(arg0);
        break;

    }

    var_v0 = guiTextBracketWidgetPostUpdateNoop_Metropolis(arg0);
    return (s32) var_v0;
  }
}
