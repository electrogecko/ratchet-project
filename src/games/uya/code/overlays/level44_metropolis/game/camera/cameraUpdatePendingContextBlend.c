/* shelf-compile-profile: opt_stack */

typedef int qword __attribute__((mode(TI)));

struct CamCtx {
    qword m0;
    qword m1;
    qword m2;
    qword m3;
};

struct CamBlend {
    short active;
    unsigned char idx;
    char pad[16 - 3];
    char buf0[96];
    char buf1[16];
};

struct CamState {
    qword m0;
    char pad[672 - 16];
    struct CamBlend blend;
    char pad2[896 - 672 - sizeof(struct CamBlend)];
    qword m1;
    qword m2;
    qword m3;
    char pad3[1120 - 944];
};

extern struct CamState g_playerCameraBlocks[1];

extern int cameraTickLinearContextBlend_Metropolis(struct CamCtx *, void *);
extern int cameraTickTimedContextBlend_Metropolis(struct CamCtx *, void *);

void cameraUpdatePendingContextBlend_Metropolis(struct CamCtx *ctx) {
    struct CamBlend *b = &g_playerCameraBlocks[*(int *)((char *)ctx + 148)].blend;
    int ok;
    if (b->idx == 0) {
        ok = cameraTickLinearContextBlend_Metropolis(ctx, b->buf0);
    } else {
        ok = cameraTickTimedContextBlend_Metropolis(ctx, b->buf1);
    }
    if (ok) {
        struct CamState *s = &g_playerCameraBlocks[*(int *)((char *)ctx + 148)];
        s->m1 = ctx->m0;
        s->m2 = ctx->m1;
        s->m3 = ctx->m2;
        s->m0 = ctx->m3;
        b->active = 0;
        b->idx = 0;
    }
}
