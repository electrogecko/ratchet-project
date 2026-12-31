#ifndef UYA_METROPOLIS_PROJECTED_QUAD_H
#define UYA_METROPOLIS_PROJECTED_QUAD_H

#include "metropolis_effect_quad.h"
#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const void *matrix);
extern void vaSetupEffectTex_Metropolis(unsigned char *quad, int id, int mode, unsigned long alpha);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);
extern void matrixFromEuler3x3_Metropolis(void *out, const float *angles);
extern float D_002433F0[4][4];
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCross_Metropolis(float *out, const float *left, const float *right);
extern float D_0024A040[][280];
extern int D_00241298;
extern void vaVU0_addGSRegister_Metropolis(unsigned reg, unsigned long value);
extern void renderProjectEffectPointToScreen_Metropolis(float *position, float *u, float *v);
extern int randomIntMod_Metropolis(int limit);
extern float randomFloatRange_Metropolis(float low, float high);

#endif
