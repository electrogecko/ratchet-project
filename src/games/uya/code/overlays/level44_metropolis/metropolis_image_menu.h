#ifndef METROPOLIS_IMAGE_MENU_H
#define METROPOLIS_IMAGE_MENU_H

typedef struct {
    unsigned char active;
    unsigned char pad[3];
    int firstRow, selectedRow, rows, visible, columns, flags, scrollDirection;
    float x[4], field48[4], field64[4];
    float y, step, offset;
    float tickX;
    int field96[4];
    float tickOffset;
    int field116;
    float scroll;
    int field124[8];
    unsigned int tickCount;
    float spacing[2];
    unsigned char field168, field169;
    float field172;
    char *cells;
} PreloadedImageMenu;

#endif
