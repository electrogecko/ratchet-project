// shelf-compile-profile: g8_opt_stack_fpu2_divret_ps2eeas_g8

struct PlayerMoveSpaceGetZ;
extern float playerGetMovementSpaceZ_Metropolis(struct PlayerMoveSpaceGetZ *p, float *pos);

float playerResolveMovementSpaceVerticalStep_Metropolis(struct PlayerMoveSpaceGetZ *player,
    const float *position, float *velocity, int *steps, float gravity)
{
    int n;
    float height;

    /* Retail divides by gravity without a zero check in all three modes. */
    switch (*((unsigned char *)player + 6662)) {
    case 0:
        n = (int)(velocity[2] / gravity);
        height = position[2] + velocity[2] * n - ((n * n + n) >> 1) * gravity;
        if (steps)
            *steps = n;
        return height;
    case 1:
    case 2: {
        int projected = (int)(playerGetMovementSpaceZ_Metropolis(player, velocity) / gravity);
        if (steps)
            *steps = projected;
        return position[2] + velocity[2] * 0.5f;
    }
    }
    return 0.0f;
}
