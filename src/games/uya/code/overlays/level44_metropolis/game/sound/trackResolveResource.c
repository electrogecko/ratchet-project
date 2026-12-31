// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    int main, alternate;
} Pair;

typedef struct {
    Pair items[41];
    int pad;
} Entry;

typedef struct {
    char pad[183];
    unsigned char language;
} Config;

typedef struct {
    char pad[26980];
    int base;
    char gap[1016];
    int tracks[400];
} Special;

typedef struct {
    char pad[4740];
    int base;
    char gap[3056];
    Pair bank5[122];
    char gap2[4];
    int bank1Base;
    int bank1[5613];
    int sharedBase;
    Pair shared[770];
    char gap4[4];
    int commonBase;
} Resources;

extern Config D_001A5990;
extern Special D_001EC468;
extern Resources D_001F0B80;
extern Entry D_000ADB00[], D_001F9DA0[], D_000ADB04[], D_001F9DA4[];

void trackResolveResource_Metropolis(int id, int *out, int *other)
{
    *out = 0;
    *other = 0;

    /* The 1000, 2000, 6000 and 7000 banks map languages 0 and 1 to the same row. */
    if (id >= 7000) {
        int lang = D_001A5990.language;
        int offset;
        if (lang)
            lang--;
        offset = *(int *)((unsigned)&D_001EC468 + id * 4 + lang * 1600);
        if (offset)
            *out = offset + D_001EC468.base;
    } else if (id >= 6000) {
        int lang = D_001A5990.language;
        int offset;
        if (lang)
            lang--;
        lang -= 6000;
        offset = D_001F0B80.shared[id + lang].main;
        if (offset)
            *out = D_001F0B80.sharedBase + offset;
    } else if (id >= 5000) {
        int offset = D_001F0B80.bank5[id - 5000].main;
        if (offset)
            *out = D_001F0B80.base + offset;
    } else if (id >= 4000) {
        /* This base includes the 4000-entry bias. Each record spans 332 bytes. */
        int offset = *(int *)(D_001A5990.language * sizeof(Pair) + id * sizeof(Entry) + (unsigned)D_000ADB00);
        if (offset) {
            int second;
            *out = D_001F0B80.base + offset;
            second = D_000ADB04[id].items[D_001A5990.language].main;
            if (second)
                *other = D_001F0B80.base + second;
        }
    } else if (id >= 3000) {
        int offset = D_001F0B80.shared[id - 3000].main;
        if (offset)
            *out = D_001F0B80.sharedBase + offset;
    } else if (id >= 2000) {
        int lang = D_001A5990.language;
        int offset;
        if (lang)
            lang--;
        lang -= 2000;
        offset = D_001F0B80.shared[id + lang].main;
        if (offset)
            *out = D_001F0B80.sharedBase + offset;
    } else if (id >= 1000) {
        int lang = D_001A5990.language;
        int offset;
        if (lang)
            lang--;
        lang -= 1000;
        offset = D_001F0B80.bank1[id + lang];
        if (offset)
            *out = D_001F0B80.bank1Base + offset;
    } else {
        int offset = *(int *)(D_001A5990.language * sizeof(Pair) + id * sizeof(Entry) + (unsigned)D_001F9DA0);
        if (offset) {
            int second;
            *out = D_001F0B80.commonBase + offset;
            second = D_001F9DA4[id].items[D_001A5990.language].main;
            if (second)
                *other = D_001F0B80.commonBase + second;
        }
    }
}
