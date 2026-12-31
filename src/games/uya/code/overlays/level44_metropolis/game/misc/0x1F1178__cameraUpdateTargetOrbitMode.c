// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct
{
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

struct CamInner
{
    char pad0[0x100];
    int mode;
    char pad104[0x34];
    int f138;
};
struct CamSub
{
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    Vec4 v3;
};
struct CamEntry
{
    char pad0[0x54];
    struct CamSub *sub;
    char pad58[0xF8];
    struct CamInner inner;
    char pad28c[0x98];
    int f324;
    char pad328[0x138];
};
struct SubTarget
{
    int f0;
    int f4;
    int f8;
};
struct CamTarget
{
    char pad0[0x80];
    int f80;
    char pad84[0x34];
    struct SubTarget subB8;
};
struct CamCtx
{
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    Vec4 v3;
    char pad40[0x30];
    struct CamTarget *target;
    char pad74[0x20];
    int idx;
};

extern struct CamEntry vaGAME_CAMERA_Metropolis[4];
extern void cameraInitTargetOrbitMode_Metropolis(struct CamCtx *);
extern void cameraUpdateTargetOrbitTransform_Metropolis(struct CamCtx *);
extern void cameraCommitBlendedContextVector_Metropolis(int, Vec4 *, float);

void cameraUpdateTargetOrbitMode_Metropolis(struct CamCtx *ctx)
{
    struct CamEntry *ce = &vaGAME_CAMERA_Metropolis[ctx->idx];
    struct CamInner *in = &ce->inner;
    struct SubTarget *st = &ctx->target->subB8;
    int m = in->mode;
    if (m == 0x2B || (unsigned int)(m - 0x23) < 3)
    {
        if (st->f8 != in->f138)
        {
            ce->sub->v3 = ctx->v3;
            ce->sub->v0 = ctx->v0;
            ce->sub->v1 = ctx->v1;
            ce->sub->v2 = ctx->v2;
            cameraInitTargetOrbitMode_Metropolis(ctx);
            vaGAME_CAMERA_Metropolis[ctx->idx].f324 = 0x2D;
        }
    }
    cameraUpdateTargetOrbitTransform_Metropolis(ctx);
    cameraCommitBlendedContextVector_Metropolis(ctx->idx, &ctx->v3, 0.5f);
    ctx->target->f80 = 0;
}
