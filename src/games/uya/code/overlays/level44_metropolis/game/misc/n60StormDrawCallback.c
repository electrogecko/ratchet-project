/* shelf-compile-profile: opt_stack */

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
void n60StormDrawEmitSparkParticle_Metropolis(void *);
f32 randomAngleRadians_Metropolis(void);
f32 randomFloatRange_Metropolis(f32, f32);
void vaDrawBillboardQuad_Metropolis(const f32 *, s32, u32, s32, f32, f32, f32);
s32 vaFastDecTimeShort_Metropolis(s16 *);
struct Data
{
  f32 pos0[4];
  f32 pos10[16];
  s16 timer50;
  u8 pad52[0x12];
  s16 unk64;
};
struct Moby
{
  u8 pad0[0x20];
  u8 state;
  u8 pad21[0x47];
  struct Data *unk68;
  u8 pad6C[0x3E];
  s16 oclass;
};
void n60StormDrawCallback_Metropolis(struct Moby *arg0)
{
  struct Data *s1;
  if ((((((arg0 != ((void *) 0)) && (arg0->oclass == 0x1094)) && (arg0->state != 0xFE)) && (arg0->state != 0xFD)) && ((s1 = arg0->unk68) != ((void *) 0))) && (vaFastDecTimeShort_Metropolis(&s1->timer50) == 0))
  {
    n60StormDrawEmitSparkParticle_Metropolis(arg0);
    n60StormDrawEmitSparkParticle_Metropolis(arg0);
    if (s1->unk64 != 0)
    {
      vaDrawBillboardQuad_Metropolis(s1->pos0, 0x31, 0x3F204090U, 1, 0.6f, 0.0f, randomAngleRadians_Metropolis());
      vaDrawBillboardQuad_Metropolis(s1->pos0, 0x31, 0x3F204090U, 1, 0.6f, 0.0f, randomAngleRadians_Metropolis());
      vaDrawBillboardQuad_Metropolis(s1->pos0, 0xB, 0x3F204090U, 1, 0.6f, 0.08f, 0.0f);
      vaDrawBillboardQuad_Metropolis(s1->pos0, 0x41, 0x3F909090U, 1, 0.75f, 0.0f, randomFloatRange_Metropolis(30.0f, 60.0f) * 0.017453292f);
      return;
    }
    vaDrawBillboardQuad_Metropolis(s1->pos10, 0x31, 0x3F204090U, 1, 0.6f, 0.0f, randomAngleRadians_Metropolis());
    vaDrawBillboardQuad_Metropolis(s1->pos10, 0x31, 0x3F204090U, 1, 0.6f, 0.0f, randomAngleRadians_Metropolis());
    vaDrawBillboardQuad_Metropolis(s1->pos10, 0xB, 0x3F204090U, 1, 0.6f, 0.08f, 0.0f);
    vaDrawBillboardQuad_Metropolis(s1->pos10, 0x41, 0x3F909090U, 1, 0.75f, 0.0f, randomFloatRange_Metropolis(30.0f, 60.0f) * 0.017453292f);
  }
}
