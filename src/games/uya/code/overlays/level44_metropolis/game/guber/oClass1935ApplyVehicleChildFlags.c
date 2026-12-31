// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5F30 D_001DCD4C

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    int index[3];
    short request, mode;
    u8 binding[16];
} Link;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, pad1[15], draw, pad2[55];
    Link *link;
    u8 pad3[80], action, pad4[67];
} Moby;

typedef struct {
    u8 pad[656];
    Vector target;
    u8 pad1[80];
    int reset, pad2;
    unsigned flags;
} Child;

extern Moby *D_001DCD4C;
extern signed char *D_001D5F30;
extern void mobyTerrainInstanceUpdateBinding_Metropolis(Moby *, void *, int);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern Child *vehicleChildFindByOwner_Metropolis(Moby *);
extern float vecDot3_Metropolis(float *, float *);

void oClass1935ApplyVehicleChildFlags_Metropolis(Moby *obj)
{
    Link *p = obj->link;
    int index = -1;

    if (obj->state == 0) {
        obj->draw = 255;
        mobyTerrainInstanceUpdateBinding_Metropolis(obj, p->binding, -1);
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
    } else if (obj->state == 1) {
        if (p->request) {
            switch (p->request) {
            case 1:
                index = p->index[0];
                break;
            case 2:
                index = p->index[1];
                break;
            case 3:
                index = p->index[2];
                break;
            case 4:
                if (p->index[0] >= 0 && D_001D5F30[392])
                    index = p->index[0];
                else if (p->index[1] >= 0 && D_001D5F30[393])
                    index = p->index[1];
                else if (p->index[2] >= 0 && D_001D5F30[394])
                    index = p->index[2];
                break;
            }
            p->request = 0;
        }
        mobyTerrainInstanceUpdateBinding_Metropolis(obj, p->binding, -1);
    }

    if (index >= 0) {
        Moby *owner = &D_001DCD4C[index];
        Child *child = vehicleChildFindByOwner_Metropolis(owner);
        Vector delta;

        storeLoadedDifferenceXYZ(delta, child->target, owner->pos);
        if (p->mode != -1 && (vecDot3_Metropolis(delta, delta) < 0.2f ||
            owner->action == 8 || owner->action == 10 || owner->action == 7))
            child->flags |= 0x400;
        if (p->mode == 0)
            child->flags = (child->flags & ~0x200) | 0x100;
        else if (p->mode == 1)
            child->flags = (child->flags & ~0x100) | 0x200;
        if (owner->action == 8) {
            owner->action = 7;
            child->reset = 1;
        }
    }
}
