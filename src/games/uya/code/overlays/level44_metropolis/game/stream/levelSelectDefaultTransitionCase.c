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
s32 levelSelectDefaultTransitionCase_Metropolis(void)
{
  s32 var_v0;
  var_v0 = levelTrySelectTransitionCase_Metropolis(0x1C, 8, 0);
  if (var_v0 == 0)
  {
    var_v0 = levelTrySelectTransitionCase_Metropolis(8, 8, 0);
    if (var_v0 == 0)
    {
      var_v0 = levelTrySelectTransitionCase_Metropolis(8, 0x1B, 0);
      if (var_v0 == 0)
      {
        var_v0 = levelTrySelectTransitionCase_Metropolis(8, 0x1C, 0);
        if (var_v0 == 0)
        {
          var_v0 = levelTrySelectTransitionCase_Metropolis(-1, 8, 0x11);
          if (var_v0 == 0)
          {
            var_v0 = (s32) (*((u8 *) 0x24158C));
            if (var_v0 != 0)
            {
              var_v0 = levelTrySelectTransitionCase_Metropolis(8, -1, 0x12);
            }
          }
        }
      }
    }
    return var_v0;
  }
}
