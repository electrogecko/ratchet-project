#ifndef UYA_METROPOLIS_TEXT_BRACKET_H
#define UYA_METROPOLIS_TEXT_BRACKET_H

typedef struct {
    float *position;
    float *visible;
    unsigned int *inside, *border;
    char left[60], right[60];
    unsigned char text[256];
    int halfWidth, halfHeight, lines, pad, timer, xPad, yPad, font, state, flags;
    float extent;
    int width;
    unsigned char *starts[30];
} TextBracketWidget;

#endif
