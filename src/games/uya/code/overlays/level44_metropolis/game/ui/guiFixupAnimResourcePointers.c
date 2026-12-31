// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    unsigned long packet;
    short y, x;
    short width, height;
} AnimTexture;

typedef struct {
    short pad[3];
    short count;
    int reserved;
    float scale;
    unsigned int first, second;
    AnimTexture *textures;
    unsigned int fourth, optional;
} AnimResource;

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

AnimResource *guiFixupAnimResourcePointers_Metropolis(AnimResource *anim)
{
    int *data;
    int i;

    anim->first += (unsigned int)anim;
    anim->second += (unsigned int)anim;
    anim->textures = (AnimTexture *)((unsigned int)anim->textures + (unsigned int)anim);
    anim->fourth += (unsigned int)anim;
    if (anim->optional)
        anim->optional += (unsigned int)anim;

    anim->scale *= 0.00321160164f;
    /* Convert the four source words in place before advancing. */
    data = (int *)anim->textures;
    for (i = 0; i < anim->count; i++) {
        int x = data[0] >> 4;
        int y = data[1] >> 4;
        int width = data[2];
        int height = data[3];

        anim->textures[i].x = x;
        anim->textures[i].y = y;
        anim->textures[i].width = 30 - leadingBits(width);
        anim->textures[i].height = 30 - leadingBits(height);
        anim->textures[i].packet = 0;
        data += 4;
    }
    return anim;
}
