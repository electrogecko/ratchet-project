/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4;
typedef struct { char pad[144]; float z; char pad2[68]; unsigned short unkD8; } GroundObj;
typedef struct { char pad[28]; GroundObj *obj; } PulsePv;
typedef struct { char pad[16]; Vec4 pos; char pad2[72]; PulsePv *pVar; } PulseMoby;
typedef struct { char pad[58]; short unk3A; char pad2[13]; unsigned char flag49; } ColorPulse;

int vaCollLineFix_Metropolis(Vec4 *, Vec4 *, int, PulseMoby *, int);
unsigned short vaCollHotspot_Metropolis(void);

void mobyColorPulseResetMaskState_Metropolis(PulseMoby *m, ColorPulse *cp) {
    cp->unk3A = -1;
    if (cp->flag49 != 0) {
        GroundObj *obj = m->pVar->obj;
        if (obj != 0) {
            if (m->pos.z - obj->z < 0.5f) {
                cp->unk3A = obj->unkD8;
            }
        } else {
            Vec4 a, b;
            *(u128 *)&a = *(u128 *)&m->pos;
            *(u128 *)&b = *(u128 *)&m->pos;
            a.z += 1.0f;
            b.z -= 0.5f;
            if (vaCollLineFix_Metropolis(&a, &b, 31, m, 0) != 0) {
                cp->unk3A = vaCollHotspot_Metropolis();
            }
        }
    }
}
