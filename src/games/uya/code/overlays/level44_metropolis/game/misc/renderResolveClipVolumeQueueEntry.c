// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct {
    int pad[4];
    float *out;
    unsigned depth;
    int reserved[3];
    short width, height;
    int tail[2];
} ClipVolume;

extern ClipVolume D_259360[];

void renderResolveClipVolumeQueueEntry_Metropolis(const unsigned *src, int slot)
{
    ClipVolume *entry = &D_259360[slot];
    int count = entry->width * entry->height;
    int hits = 0;
    int i;

    for (i = 0; i < count; i++) {
        if ((src[i] & 0xffffff) > entry->depth)
            hits++;
    }

    /* Retail divides by the full sample count without a zero guard. */
    {
        int visible = count - hits;
        register ClipVolume *queue __asm__("$4") = D_259360;
        float *out = queue[slot].out;

        *out = (float)visible / count;
    }
}
