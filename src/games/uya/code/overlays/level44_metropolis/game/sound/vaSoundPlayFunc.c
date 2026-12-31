// shelf-compile-profile: g8_opt_stack_emitters_ps2eeas_g8
// shelf-hoist-only: D_001D86F4

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x1c
    /* 0x000 */ float near;
    /* 0x004 */ float far;
    /* 0x008 */ char pad[8];
    /* 0x010 */ int low;
    /* 0x014 */ int high;
    /* 0x018 */ u8 kind;
    /* 0x019 */ u8 reserved;
    /* 0x01a */ unsigned short id;
} Sound;

typedef struct { // 0x80
    /* 0x000 */ unsigned handle;
    /* 0x004 */ Sound *sound;
    /* 0x008 */ unsigned short id;
    /* 0x00a */ short channel;
    /* 0x00c */ short volume;
    /* 0x00e */ short pitch;
    /* 0x010 */ u8 active;
    /* 0x011 */ u8 gap[2];
    /* 0x013 */ u8 serial;
    /* 0x014 */ int value;
    /* 0x018 */ int unused;
    /* 0x01c */ int state;
    /* 0x020 */ Vector position;
    /* 0x030 */ Vector velocity;
    /* 0x040 */ int count;
    /* 0x044 */ int pad[3];
    /* 0x050 */ float scale;
    /* 0x054 */ int age;
    /* 0x058 */ int flags;
    /* 0x05c */ char tail[36];
} Emitter;

typedef struct { // 0x1ac0
    /* 0x000 */ char pad[192];
    /* 0x0c0 */ Emitter slots[52];
} Bank;

typedef struct { // 0x20
    /* 0x000 */ char pad[16];
    /* 0x010 */ Vector position;
} Moby;

typedef struct { // 0x460
    /* 0x000 */ Vector position;
    /* 0x010 */ char pad[1104];
} Player;

extern Bank D_001FE1A0;
extern Player D_0024A040[];
extern int D_00242A94, D_00241268;
extern u8 D_001D86F4;
extern int soundFindFreeHandleSlot_Metropolis(Moby *);
extern float vecDistance_Metropolis(float *, float *);
extern int soundEvaluateAttenuationCurve_Metropolis(Sound *, int, float, float, float);
extern int soundEvaluateEmitterAttenuation_Metropolis(Emitter *, float *, int, int);
extern int randomIntMod_Metropolis(int);

#define EMITTER(offset) (((Bank *)((char *)&D_001FE1A0 + (offset)))->slots[0])

int vaSoundPlayFunc_Metropolis(Sound *sound, int flags, Moby *moby, float *position, int volume)
{
    register int amount __asm__("$20") = 0;
    int result;
    int offset, slot;
    register int stride __asm__("$4");
    int value, i;
    int kind = !sound->kind;

    if (!(flags & 4)) {
        int reject = kind ^ 1;
        __asm__ ("" : "+r"(reject));
        if (reject)
            return -1;
        __asm__("");
    } else {
        if (kind)
            return -1;
    }

    slot = soundFindFreeHandleSlot_Metropolis(moby);
    result = slot;
    if (slot >= 0) {
        __asm__ ("" : "+m"(result));
        stride = result * 128;
        __asm__ ("" : "+r"(stride));
        offset = stride;
        __asm__ ("" : "+r"(offset));

        EMITTER(stride).age = 0;
        EMITTER(stride).sound = sound;
        EMITTER(stride).id = sound->id;
        EMITTER(stride).channel = -1;
        EMITTER(stride).scale = -1.f;
        EMITTER(stride).volume = volume;
        EMITTER(stride).state = 0;
        EMITTER(stride).count = 0;
        clearQuadword(EMITTER(stride).velocity);

        if (position || moby) {
            if (moby) {
                *(UyaQuadword *)EMITTER(offset).position = *(UyaQuadword *)moby->position;
                EMITTER(stride).position[2] += 1.f;
            } else {
                *(UyaQuadword *)EMITTER(offset).position = *(UyaQuadword *)position;
            }
        } else {
            flags |= 17;
            clearQuadword(EMITTER(offset).position);
        }

        /* Split screen sums listener contributions before applying the shared cap. */
        if (!(flags & 16)) {
            if (D_00242A94) {
                int delta = offset;
                __asm__ ("" : "+r"(delta));
                for (i = 0; i < D_00242A94 + 1; i++) {
                    float distance = vecDistance_Metropolis((float *)((char *)&D_001FE1A0 + 224 + delta), D_0024A040[i].position);
                    Sound *s = EMITTER(offset).sound;
                    amount += soundEvaluateAttenuationCurve_Metropolis(s, 1, distance, s->near, s->far);
                }
                {
                    int cap = 1024 - D_00241268;
                    amount = amount < cap ? amount : cap;
                }
            } else {
                amount = soundEvaluateEmitterAttenuation_Metropolis((Emitter *)((char *)&D_001FE1A0 + 192 + offset), (float *)((char *)&D_001FE1A0 + 224 + offset), 0, 0);
            }
        } else
            amount = volume;

        if (amount < 32)
            return -1;

        EMITTER(offset).flags = flags;
        EMITTER(offset).active = 7;
        EMITTER(offset).pitch = 0;
        __asm__ ("" : : : "memory");
        {
            int upper = sound->high;
            __asm__ ("" : "+r"(upper));
            value = upper;
        }
        if (value != sound->low)
            value = randomIntMod_Metropolis(value - sound->low) + sound->low;
        __asm__ ("" : "+r"(offset) : : "memory");
        __asm__ ("" : : "r"(value));

        EMITTER(offset).serial = D_001D86F4++;
        EMITTER(offset).value = value;
        EMITTER(offset).handle = 0xffffffffU;
        EMITTER(offset).unused = 0;
    } else {
        __asm__ ("" : : : "memory");
        result = -1;
    }
    __asm__ ("" : "+m"(result));
    return result;
}
