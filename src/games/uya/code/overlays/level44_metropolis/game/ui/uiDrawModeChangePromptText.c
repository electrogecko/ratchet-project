extern int D_00240578;
extern int D_00240488, D_0024048C;
extern unsigned char D_002484F0, D_00242B2C, D_00242B2D;
extern char D_00243B38[], D_00243B40[], D_00243B50[], D_00243B68[], D_002B2430[];
extern char *vaUiMsgStringFunc_Metropolis(int);
extern void func_120048(char *, char *, char *, int, int, char *);
extern void vaFontPrintFunc_Metropolis(float, float, unsigned long, char *, int, float, float, int, int, float, float, unsigned long);

void uiDrawModeChangePromptText_Metropolis(void)
{
    char *message = D_00243B38, *left = 0;
    int draw = 1;
    char *right = 0;

    switch (D_00240578) {
    case 8:
        left = vaUiMsgStringFunc_Metropolis(2275);
        right = vaUiMsgStringFunc_Metropolis(2271);
        message = vaUiMsgStringFunc_Metropolis(419);
        break;
    case 14:
        if (D_002484F0)
            goto fallback;
        /* Fall through to the two-button prompt. */
    case 15:
        left = vaUiMsgStringFunc_Metropolis(2275);
        right = vaUiMsgStringFunc_Metropolis(2271);
        message = vaUiMsgStringFunc_Metropolis(415);
        break;
    case 12: case 13: case 31: case 32:
        message = vaUiMsgStringFunc_Metropolis(431);
        break;
    case 9: case 10:
        message = vaUiMsgStringFunc_Metropolis(429);
        break;
    case 16: case 17:
        message = vaUiMsgStringFunc_Metropolis(430);
        break;
    case 25: case 29:
        message = vaUiMsgStringFunc_Metropolis(427);
        break;
    case 23: case 30:
        message = vaUiMsgStringFunc_Metropolis(428);
        break;
    case 19:
        message = vaUiMsgStringFunc_Metropolis(432);
        left = vaUiMsgStringFunc_Metropolis(2270);
        break;
    case 20:
        message = vaUiMsgStringFunc_Metropolis(434);
        left = vaUiMsgStringFunc_Metropolis(2270);
        break;
    case 3:
        message = vaUiMsgStringFunc_Metropolis(404);
        break;
    case 21:
        if (D_002484F0) {
            message = vaUiMsgStringFunc_Metropolis(405);
            left = vaUiMsgStringFunc_Metropolis(4584);
        } else if (D_00242B2C) {
            func_120048(D_002B2430, D_00243B40, D_00243B50, 1, 1,
                        vaUiMsgStringFunc_Metropolis(410));
            message = D_002B2430;
            left = vaUiMsgStringFunc_Metropolis(2274);
            right = vaUiMsgStringFunc_Metropolis(2271);
        } else {
            message = vaUiMsgStringFunc_Metropolis(408);
            left = vaUiMsgStringFunc_Metropolis(4584);
        }
        break;
    case 24:
        message = vaUiMsgStringFunc_Metropolis(434);
        left = vaUiMsgStringFunc_Metropolis(2270);
        break;
    case 22:
        message = vaUiMsgStringFunc_Metropolis(433);
        left = vaUiMsgStringFunc_Metropolis(2270);
        break;
    case 27:
        left = vaUiMsgStringFunc_Metropolis(2274);
        right = vaUiMsgStringFunc_Metropolis(2271);
        func_120048(D_002B2430, D_00243B40, D_00243B68, 1, 1,
                        vaUiMsgStringFunc_Metropolis(4584));
        message = D_002B2430;
        break;
    case 26:
        left = vaUiMsgStringFunc_Metropolis(2274);
        right = vaUiMsgStringFunc_Metropolis(2271);
        message = vaUiMsgStringFunc_Metropolis(421);
        break;
    case 4: case 5: case 6:
        if (D_00242B2C && !D_002484F0) {
            left = vaUiMsgStringFunc_Metropolis(2274);
            right = vaUiMsgStringFunc_Metropolis(2271);
            message = vaUiMsgStringFunc_Metropolis(411);
        } else if (D_00242B2D) {
            left = vaUiMsgStringFunc_Metropolis(2274);
            message = vaUiMsgStringFunc_Metropolis(411);
        } else {
            if (D_002484F0) {
    case 7:
    fallback:
                message = vaUiMsgStringFunc_Metropolis(405);
            } else {
                message = vaUiMsgStringFunc_Metropolis(413);
            }
            left = vaUiMsgStringFunc_Metropolis(4584);
        }
        break;
    default:
        draw = 0;
        break;
    }

    if (draw) {
        if (message)
            vaFontPrintFunc_Metropolis(D_00240488, D_0024048C,
                                       0x8066ccffUL, message, -1,
                                       1.f, 1.f, 1, 0, 0.f, 0.f, 0x80000000UL);
        if (left) {
            register char *label __asm__("$5") = left;

            /* Keep the label in a1 across the coordinate loads. */
            __asm__ ("" : : "r"(label));
            __asm__ ("" : "+r"(label));
            vaFontPrintFunc_Metropolis(D_00240488 - 100, D_0024048C + 70,
                                       0x8066ccffUL, label, -1,
                                       1.f, 1.f, 1, 0, 0.f, 0.f, 0x80000000UL);
        }
        if (right) {
            register char *label __asm__("$5") = right;

            /* Keep the label in a1 across the coordinate loads. */
            __asm__ ("" : : "r"(label));
            __asm__ ("" : "+r"(label));
            vaFontPrintFunc_Metropolis(D_00240488 + 100, D_0024048C + 70,
                                       0x8066ccffUL, label, -1,
                                       1.f, 1.f, 1, 0, 0.f, 0.f, 0x80000000UL);
        }
    }
}
