typedef struct GuberHero
{
    unsigned char reserved00[0x1c];
    void *moby;
} GuberHero;

typedef struct GuberFamily1
{
    unsigned char reserved00[0x40];
    void *object;
} GuberFamily1;

void *guberHeroGetMoby_Metropolis(GuberHero *object)
{
    return object->moby;
}

void guberFamily1InitInstanceNoop_Metropolis(void *object)
{
    (void)object;
}

void guberFamily1ActiveUpdateNoop_Metropolis(void *object)
{
    (void)object;
}

void *guberFamily1GetObjectField40_Metropolis(GuberFamily1 *object)
{
    return object->object;
}
