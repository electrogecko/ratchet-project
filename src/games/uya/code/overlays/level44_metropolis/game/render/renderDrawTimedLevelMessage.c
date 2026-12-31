// shelf-compile-profile: g8_opt_stack_caption_ps2eeas_g8

typedef unsigned char u8;

typedef struct { // 0x12
    /* 0x00 */ short start;
    /* 0x02 */ short end;
    /* 0x04 */ short offset[7];
} Caption;

typedef struct { // 0x50
    /* 0x00 */ char pad[52];
    /* 0x34 */ int frame;
    /* 0x38 */ char gap[20];
    /* 0x4c */ Caption *captions;
} Level;

typedef struct { // 0xb8
    /* 0x00 */ char pad[6];
    /* 0x06 */ u8 enabled;
    /* 0x07 */ char gap[166];
    /* 0xad */ u8 compact;
    /* 0xae */ char tail[9];
    /* 0xb7 */ u8 language;
} Options;

typedef struct { // 0x20
    /* 0x00 */ short pad[5];
    /* 0x0a */ short y;
    /* 0x0c */ short width;
    /* 0x0e */ short height;
    /* 0x10 */ short unused;
    /* 0x12 */ unsigned short flags;
    /* 0x14 */ char tail[12];
} Window;

extern Level D_00259180;
extern Options D_001A5990;
extern int D_00240484;
extern void font1PrintCentered_Metropolis(int, int, long, u8 *, int);
extern void font1PrintLeftAligned_Metropolis(int, int, long, u8 *, int);
extern void fontSetWindow_Metropolis(Window *, int, int, int, int, int, int, int, int);
extern void font1PrintWindow_Metropolis(Window *, long, u8 *, int);
extern unsigned func_120884(u8 *);
extern void renderDrawMessageBoxBorder_Metropolis(int, int, int, int, int, int);

#define MESSAGE ((u8 *)D_00259180.captions + cap->offset[lang])

void renderDrawTimedLevelMessage_Metropolis(void)
{
    Caption *cap, *end;
    Window window;
    int lang, row;

    if (!D_00259180.captions)
        return;

    lang = 0;
    if (D_001A5990.language == 5)
        lang = D_001A5990.language - 2;
    else if (D_001A5990.language == 4)
        lang = D_001A5990.language;
    else if (D_001A5990.language >= 2 && D_001A5990.language <= 5)
        lang = D_001A5990.language - 1;

    end = (Caption *)((u8 *)D_00259180.captions + D_00259180.captions->offset[0]);
    cap = D_00259180.captions;
    row = 208;
    for (; cap < end; cap++) {
        long color;
        register int index __asm__("$7");
        int y, alpha, width, height;
        int start = cap->start, finish, remaining;
        int frame = D_00259180.frame;

        if (frame < start || frame > (finish = cap->end))
            continue;
        if (!D_001A5990.enabled && MESSAGE[0] != '*')
            continue;

        if (MESSAGE[0] == '*') {
            int opacity, top;

            top = 64;
            opacity = 0xb0000000;
            if (MESSAGE[1] != '*')
                top = D_00240484 - 200;
            else if (D_001A5990.compact)
                top = 24;
            if (cap->end - D_00259180.frame < 18)
                opacity = (unsigned)(cap->end + 1 - D_00259180.frame) << 27;
            else if (D_00259180.frame - cap->start < 18)
                opacity = (unsigned)(D_00259180.frame + 1 - cap->start) << 27;
            if (MESSAGE[1] != '*') {
                font1PrintCentered_Metropolis(256, row, opacity | 0xe0e0e0, MESSAGE + 1, -1);
                row += 20;
            } else {
                font1PrintLeftAligned_Metropolis(32, top, opacity | 0xe0e0e0, MESSAGE + 2, -1);
            }
            continue;
        }

        remaining = finish - frame;
        __asm__ ("" : : : "memory");
        y = D_00240484 - 100;
        if (D_001A5990.compact)
            y = D_00240484 - 54;

        alpha = 128;
        if (remaining < 8)
            alpha = (finish + 1 - frame) << 4;
        else if (frame - start < 8)
            alpha = (frame + 1 - start) << 4;

        fontSetWindow_Metropolis(&window, 200, 420, 40, 472, 256, y, 18, 7);
        {
            register int packed __asm__("$5");
            register int high __asm__("$2");
            register int rgb __asm__("$3");
            register int shade __asm__("$5");
            register int blue __asm__("$4");

            shade = alpha + (alpha >> 1);
            blue = shade << 16;
            rgb = shade | (shade << 8);
            rgb |= blue;
            index = cap->offset[lang];
            high = (unsigned)alpha << 24;
            packed = rgb | high;
            __asm__ ("" : "+r"(index));
            color = packed;
        }
        font1PrintWindow_Metropolis(&window, color,
            (u8 *)D_00259180.captions + index, -1);

        window.y -= 4;
        height = (window.height >> 1) + 5;
        width = (window.width >> 1) + 10;
        if (window.y + height > D_00240484 - 20)
            window.y = D_00240484 - 20 - height;
        window.flags &= ~4;

        if (func_120884(MESSAGE) < 150) {
            renderDrawMessageBoxBorder_Metropolis(window.y - height, window.y + height,
                256 - width, 256 + width, (alpha >> 1) + (alpha >> 2), 0x40404);
            font1PrintWindow_Metropolis(&window, color, MESSAGE, -1);
        }
        break;
    }
}
