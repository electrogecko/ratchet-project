typedef struct { int pad[5], palettes[8], textures[8], unused[8], base[8]; } Groups;
typedef struct { int address; short page; unsigned char w, h; } Entry;

extern Groups *D_00248378;
extern Entry *D_00248384, *D_00248388;
extern int D_001FC608[], D_00242CB0;
extern void hudTextureApplyGroupBase_Metropolis(int, unsigned);
extern void hudTextureEmitUploadPacket_Metropolis(int, int, int, int, int, int);

void hudTextureUploadGroupEntries_Metropolis(int group, unsigned address, int immediate)
{
    register int mode __asm__("$23") = immediate;
    int cursor, i, end, first;
    Groups *groups;

    if (!D_00248378->base[group])
        hudTextureApplyGroupBase_Metropolis(0, address);

    cursor = D_001FC608[0];
    __asm__("" : : "r"(cursor));
    groups = D_00248378;
    {
        int offset = group * (int)sizeof(int);
        first = group ? groups->textures[group - 1] : 0;
        end = ((Groups *)((char *)groups + offset))->textures[0];
    }

    for (i = first; i < end; i++) {
        int page = cursor >> 8;
        int w = D_00248384[i].w;
        int h = D_00248384[i].h;
        int size = 1 << (w + h);

        hudTextureEmitUploadPacket_Metropolis(D_00248384[i].address, page, 27, w, h, mode);
        D_00248384[i].page = page;
        cursor += size * 4;
        D_00242CB0 = cursor;
    }
}
