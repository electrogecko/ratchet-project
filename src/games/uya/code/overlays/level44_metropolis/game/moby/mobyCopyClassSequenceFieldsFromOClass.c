/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;

extern u8 D_0026E850[];
extern u8 *D_0026DE00[];

void mobyCopyClassSequenceFieldsFromOClass_Metropolis(int dstOClass, int srcOClass)
{
    u8 *dst;
    u8 *src;
    int i;

    if (dstOClass == srcOClass) {
        return;
    }
    src = D_0026DE00[D_0026E850[srcOClass]];
    dst = D_0026DE00[D_0026E850[dstOClass]];
    dst[0xc] = src[0xc];
    dst[0xa] = src[0xa];
    dst[0xd] = src[0xd];
    *(int *)(dst + 0x18) = *(int *)(src + 0x18);
    *(int *)(dst + 0x1c) = *(int *)(src + 0x1c);
    *(int *)(dst + 0x28) = *(int *)(src + 0x28);
    for (i = 0; i < src[0xc]; i++) {
        *(int *)(dst + 0x48 + i * 4) = *(int *)(src + 0x48 + i * 4);
    }
}
