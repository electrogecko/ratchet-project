/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 v[4];
    int c[4];
    float uv[8];
} EffectTex80;

void vaSetupEffectTex_Metropolis(EffectTex80 *, int, int, int);

void renderSetupEffectTexture80_Metropolis(EffectTex80 *tex, int a1, int a2, float *uvs, u128 *vecs, int t1) {
    int i;
    vaSetupEffectTex_Metropolis(tex, a1, t1, 128);
    for (i = 0; i < 4; i++) {
        tex->uv[i * 2 + 0] = uvs[i * 2 + 0];
        tex->uv[i * 2 + 1] = uvs[i * 2 + 1];
        tex->c[i] = a2;
        tex->v[i] = vecs[i];
    }
}
