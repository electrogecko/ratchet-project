typedef unsigned char B;
extern B D_0024A040[];
extern int D_001DC934;

int func_004346C0(B *m, B *q)
{
    B *p = D_0024A040 + *(int *)(m + 148) * 1120;
    B *r = p + 336;
    if (!*(int *)0x2412a8 && *(int *)(r + 252) == 32 && !*(short *)(q + 134)) {
        if (D_001DC934 < 2) *(int *)(p + 1112) = 1;
        return 1;
    }
    return 0;
}
