// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[336];
    short width, height;
} Screen;
typedef struct {
    char pad[160];
    float nearZ, farZ, unused[2], factor;
    char gap[236];
    float centerX, centerY;
    char space[104];
    float halfX, halfY, scaleX, scaleY, tex, reserved;
    int mode;
    float depth, extra[2], alpha;
    int bias, left, right, top, bottom, tail[6], flags;
} Projection;
extern Projection D_00259980;
extern Screen D_00228700;
extern int D_00240480, D_00240484, D_00240488, D_0024048C;
extern int D_00240490, D_00240494, D_00240498, D_0024049C;

void renderInitScreenProjectionDefaults_Metropolis(void)
{
    D_00240480 = D_00228700.width;
    D_00240484 = D_00228700.height;
    D_00240488 = D_00240480 >> 1;
    D_0024048C = D_00240484 >> 1;
    D_00240490 = (2048 - D_00240488) << 4;
    D_00240494 = (2048 - D_0024048C) << 4;
    D_00240498 = (2048 + D_00240488) << 4;
    D_0024049C = (2048 + D_0024048C) << 4;

    D_00259980.nearZ = 32.f;
    D_00259980.farZ = 1048576.f;
    D_00259980.factor = 0.62f;
    D_00259980.halfX = D_00240480 * 0.5f;
    D_00259980.halfY = D_00240484 * 0.5f;
    D_00259980.centerY = D_00259980.centerX = 2048.f;
    D_00259980.scaleX = D_00259980.halfX * 4.f;
    D_00259980.scaleY = D_00259980.halfY * 4.f;
    D_00259980.mode = 0;
    D_00259980.depth = 524288.f;
    D_00259980.alpha = 255.f;
    D_00259980.bias = 0;
    D_00259980.left = 0;
    D_00259980.right = D_00240480 - 1;
    D_00259980.top = 0;
    D_00259980.bottom = D_00240484 - 1;
    D_00259980.flags = 0;
}
