// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D6D80

typedef struct {
    char *buffers[2];
    char pad[20];
    short buffer, a, b, page, entry, ready;
    int unused, time;
    char rest[832];
    int delay, duration;
} Carousel;
typedef struct { int pad[6], mode, count, height, duration; } Page;
extern Carousel D_002588C0;
extern Page D_00258C50[];
extern int D_001FC5D4[], D_001D6D80;
extern float D_248050;
extern void vaSetupGifPaging_Metropolis(int);
extern void mode4PageCarouselUploadTextureRect_Metropolis(char *, int, int, int);
extern void mode4PageCarouselDrawCurrentHeader_Metropolis(void);
extern void mode4PageCarouselDrawTextEntry_Metropolis(int, float);
extern void mode4PageCarouselDrawAnimatedEntry_Metropolis(int, float);
extern void vaDoGifPaging_Metropolis(void);
extern void vaDrawScreenOverlay_Metropolis(int, int, int, int);

void mode4PageCarouselRender_Metropolis(void)
{
    int i;

    if (D_002588C0.ready) {
        vaSetupGifPaging_Metropolis(0);
        mode4PageCarouselUploadTextureRect_Metropolis(
            D_002588C0.buffers[(short)(D_002588C0.buffer ^ 1)] + 16,
            D_001FC5D4[0], 512, 416);
        mode4PageCarouselDrawCurrentHeader_Metropolis();

        switch (D_00258C50[D_002588C0.page].mode) {
        case 0:
            for (i = 0; i < D_00258C50[D_002588C0.page].count; i++) {
                float alpha;
                if (D_002588C0.time < D_001D6D80)
                    alpha = (float)D_002588C0.time / D_001D6D80;
                else if (D_002588C0.time > D_00258C50[D_002588C0.page].duration - D_001D6D80)
                    alpha = (float)(D_00258C50[D_002588C0.page].duration - D_002588C0.time) / D_001D6D80;
                else
                    alpha = 1.f;
                mode4PageCarouselDrawTextEntry_Metropolis(i, alpha);
            }
            break;
        case 1:
        case 2: {
            int i;
            for (i = 0; i < D_00258C50[D_002588C0.page].count; i++) {
                int next = i + 1;
                float alpha = 1.f - (D_002588C0.time -
                    (D_00258C50[D_002588C0.page].count - next) *
                    (float)D_002588C0.delay) / D_002588C0.duration;
                mode4PageCarouselDrawAnimatedEntry_Metropolis(i, alpha);
            }
            break;
        }
        }
        vaDoGifPaging_Metropolis();
    }

    vaDrawScreenOverlay_Metropolis(0, 0, 0, (int)(D_248050 * 128.f));
}
