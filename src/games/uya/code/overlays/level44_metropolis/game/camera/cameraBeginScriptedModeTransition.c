// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    int pad[37];
    int id;
} Camera;

typedef struct {
    char pad[0x124];
    void *target;
    char gap[0x178];
    short mode;
    char reserved;
    char flag;
    char rest[20];
    float speed;
    char gap2[12];
    float rate;
    char tail[0x194];
} State;

extern State D_24A040[];
extern void cameraClearScriptedModeTransition_Metropolis(Camera *);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, void *);

void cameraBeginScriptedModeTransition_Metropolis(Camera *cam)
{
    State *state = &D_24A040[cam->id];

    if (state->mode)
        state->mode = 2;
    else
        state->mode = 1;
    state->flag = 0;
    (cam->id + D_24A040)->rate = 0.075f;
    (cam->id + D_24A040)->speed = 0.075f;
    cameraClearScriptedModeTransition_Metropolis(cam);
    if (state->target)
        vaSoundMobyPlayFunc_Metropolis(0, 0, state->target);
}
