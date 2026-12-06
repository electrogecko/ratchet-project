/* shelf-compile-profile: opt_stack */

#define NULL ((void *)0)

typedef struct RadarImageProvider_LoadSourceNow {
    int state;       /* 0x00 */
    int pad_04;
    int pad_08;
    void *source;    /* 0x0C */
    void *dest;      /* 0x10 */
} RadarImageProvider_LoadSourceNow;

void assetDecompressWadPayload_Metropolis(void *src, void *dst);
int uiRadarImageProviderLoadSourceNow_Metropolis(RadarImageProvider_LoadSourceNow *self);
int uiSetRadarImageProviderSource_Metropolis(RadarImageProvider_LoadSourceNow *self, void *source, void *dest);
void *func_004A0588(RadarImageProvider_LoadSourceNow *self);

int uiRadarImageProviderLoadSourceNow_Metropolis(RadarImageProvider_LoadSourceNow *self) {
    int status = 1;
    void *src = self->source;
    if (src != NULL) {
        void *dst = self->dest;
        if (dst != NULL) {
            assetDecompressWadPayload_Metropolis(src, dst);
        }
        status = 2;
    }
    self->state = status;
    return 1;
}

int uiSetRadarImageProviderSource_Metropolis(RadarImageProvider_LoadSourceNow *self, void *source, void *dest) {
    int ret = 0;
    if ((self->state ^ 2) == 0 || (self->state ^ 1) == 0) {
        *(void * volatile *)&self->dest = dest;
        ret = 1;
        *(void * volatile *)&self->source = source;
    }
    return ret;
}

void *func_004A0588(RadarImageProvider_LoadSourceNow *self) {
    if (self->dest != NULL) {
        return self->dest;
    }
    return self->source;
}
