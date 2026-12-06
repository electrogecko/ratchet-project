/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} Vec4;

extern u128 D_0025BA20;

int vaCollLineFix_Metropolis(Vec4 *, Vec4 *, int, int, int);

void vehicleChildSnapSpawnPosition_Metropolis(int a0, u128 *pos) {
    Vec4 a, b;
    *(u128 *)&a = *pos;
    *(u128 *)&b = *pos;
    a.z += 10.0f;
    b.z -= 10.0f;
    if (vaCollLineFix_Metropolis(&a, &b, 4, a0, 0) != 0) {
        *pos = D_0025BA20;
    } else {
        *pos = *(u128 *)&b;
    }
}
