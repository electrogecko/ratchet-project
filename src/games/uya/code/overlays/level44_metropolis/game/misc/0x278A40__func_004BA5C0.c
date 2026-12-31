// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct TerrainEntry
{
    unsigned int w0;
    char pad4[0x1C];
    unsigned int w20;
    char pad24[0xF];
    unsigned char idx;
    char pad34[0x1C];
};

struct TerrainObj
{
    char pad0[0xF];
    unsigned char count;
    char pad10[0xC];
    struct TerrainEntry *entries;
};

struct TexPair
{
    short a;
    short b;
};

extern int D_002BE100[];
extern struct TerrainObj *D_002B6C00[];
extern struct TexPair D_002BDB00[];

void func_004BA5C0(void)
{
    int *p = D_002BE100;
    while (*p >= 0)
    {
        struct TerrainObj *obj = D_002B6C00[*p];
        int i;
        struct TerrainEntry *e = obj->entries;
        for (i = 0; i < obj->count; i++, e++)
        {
            struct TexPair *tp = &D_002BDB00[e->idx];
            if (tp->a != 0)
            {
                e->w0 = (e->w0 & 0xFFFFC000) | tp->a;
            }
            if (tp->b != 0)
            {
                e->w20 = (e->w20 & 0xFFFFC000) | tp->b;
            }
        }
        p++;
    }
}
