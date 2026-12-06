/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef float f32;

struct Vec3 { f32 x, y, z, w; };
struct Mat4 { f32 m[16]; };

extern void matrixFromEuler4x4_Metropolis(struct Mat4 *, void *);
extern void matrixMultiply4x4_Metropolis(struct Mat4 *, struct Mat4 *, struct Mat4 *);
extern void matrixExtractEulerLikeRotation_Metropolis(struct Mat4 *, void *);

void playerApplyEulerDeltaToBodyRotation_Metropolis(u8 *p, f32 f12, f32 f13, f32 f14) {
    struct Vec3 v;
    struct Mat4 m2;
    struct Mat4 m1;
    v.x = f12;
    v.y = f13;
    v.z = f14;
    matrixFromEuler4x4_Metropolis(&m2, &v);
    matrixFromEuler4x4_Metropolis(&m1, p + 0xB0);
    matrixMultiply4x4_Metropolis(&m1, &m1, &m2);
    matrixExtractEulerLikeRotation_Metropolis(&m1, p + 0xB0);
}
