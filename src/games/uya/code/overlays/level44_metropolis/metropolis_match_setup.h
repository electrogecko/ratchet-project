#ifndef UYA_METROPOLIS_MATCH_SETUP_H
#define UYA_METROPOLIS_MATCH_SETUP_H

typedef struct {
    unsigned char hidden[12];
    int map, timer, phase;
    int pad[2];
    float position[2];
    int positionZ, padding;
    float rotation[4];
    char names[10][32];
    char mode[32], time[32], limit[32], values[7][32], title[32];
    char labels[11][32];
    char reserved[352];
    char tip[256];
    int tipId, minutes;
    unsigned char weapons[8];
} MatchSetup;

extern MatchSetup D_0034F680;
typedef struct {
    char pad[380];
    short scene, reserved;
    int mode;
    signed char flags[27];
    unsigned char last;
} MatchOptions;

extern MatchOptions *D_002417C0;

#endif
