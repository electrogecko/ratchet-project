/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef float f32;
typedef struct {
    f32 f0;
    u8 f4;
} PVar;
typedef struct {
    u8 pad0[0x10];
    f32 f10[3];
    u8 pad1c[7];
    u8 f23;
    u8 pad24[8];
    f32 f2c;
    u8 pad30[0x38];
    PVar* f68;
    u8 pad6c[0x54];
    u8 fc0[0x30];
    u8 ff0[0x30];
} Moby;
extern int D_00242B3C;
void effectMotionGetMovementAxisVector_Metropolis(f32*, f32*, int);
void matrixOrientToNegatedVector_Metropolis(u8*, f32*, f32*);
void matrixExtractEulerLikeRotation_Metropolis(u8*, u8*);
void vaMobyDeleteFunc_Metropolis(Moby*);
void effectOClass0307Update_Metropolis(Moby* a0) {
    PVar* p = a0->f68;
    a0->f2c *= p->f0;
    if (D_00242B3C != 0) {
        f32 tmp[16];
        effectMotionGetMovementAxisVector_Metropolis(a0->f10, tmp, 0);
        matrixOrientToNegatedVector_Metropolis(a0->fc0, tmp, &tmp[4]);
        matrixExtractEulerLikeRotation_Metropolis(a0->fc0, a0->ff0);
    }
    a0->f23 -= p->f4;
    if (a0->f23 <= p->f4) {
        vaMobyDeleteFunc_Metropolis(a0);
    }
}
