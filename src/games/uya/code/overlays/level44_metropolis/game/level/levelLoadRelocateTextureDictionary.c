typedef struct { int x, y; } Texture;
extern int D_00292FD8[];
extern char D_00293230[];
extern Texture D_00292980[];
extern int D_0024881C;
extern void memCopy_Metropolis(void *, void *, int);

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

void levelLoadRelocateTextureDictionary_Metropolis(int *header, int base, int *data, int count)
{
    int n = header[0];
    register int offset __asm__("$10") = header[2];
    int bytes = header[3];
    int *source = header + 4;

    if (n > 0) {
        register unsigned high __asm__("$2");
        register int *dest __asm__("$5");
        int start, delta;

        /* Keep the table relocation split around the dictionary base calculation. */
        __asm__ volatile ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00292FD8));
        start = (int)D_00293230;
        __asm__ ("" : "+r"(start));
        delta = offset - start;
        __asm__ volatile ("addiu %0,%1,%%lo(%2)" : "=r"(dest) : "r"(high), "i"(D_00292FD8));

        do {
            if (!*source)
                *dest = start;
            else
                *dest = *source - delta;
            dest++;
            source++;
        } while (--n);
    }

    memCopy_Metropolis(D_00293230, (char *)header + offset, bytes);
    D_0024881C = 0;
    while (D_0024881C < count) {
        int x = base + *data++;
        int u = *data++;
        int y = base + *data++;
        int v = 30 - leadingBits(*data++);

        D_00292980[D_0024881C].x = (x << 4) + u;
        D_00292980[D_0024881C].y = (y << 4) + v;
        D_0024881C++;
    }
}
