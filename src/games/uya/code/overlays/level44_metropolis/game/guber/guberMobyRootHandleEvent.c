// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct { unsigned header; } Event;
typedef struct Object Object;

typedef struct {
    char pad[20];
    void (*event)(Object *, Event *);
    void (*attach)(Object *, Object *);
} Methods;

struct Object {
    u8 id[4];
    int first, state;
    char pad[8];
    Methods *methods;
    char pad2[20];
    u8 active;
    char gap[7];
    int second;
    char gap2[12];
    int owner, pending, reserved;
    u8 dirty, changed;
};

extern Object D_0033FCC8[512];
extern void guberEventReadBytes_Metropolis(Event *, void *, int);
extern Object *guberMobyCreateDynamicFromUID_Metropolis(int, int, int, int);
extern Object *vaGuberGetObjectByUID_Metropolis(int);
extern void guberMobyApplyMasterGrant_Metropolis(Object *, int, int);
extern void guberMobyApplyMasterRelease_Metropolis(Object *, int, int);
extern void guberMobyApplyMasterTransfer_Metropolis(Object *, int, int, int);

static inline void readByte(Event *event, u8 *v)
{
    guberEventReadBytes_Metropolis(event, v, 1);
}

void guberMobyRootHandleEvent_Metropolis(Object *root, Event *event)
{
    switch (event->header & 15) {
    case 0: {
        int uid, type, parent;
        Object *o, *p;

        guberEventReadBytes_Metropolis(event, &uid, 4);
        guberEventReadBytes_Metropolis(event, &type, 4);
        guberEventReadBytes_Metropolis(event, &parent, 4);
        o = guberMobyCreateDynamicFromUID_Metropolis(type, uid, 0, 1);
        o->owner = (event->header >> 10) & 7;
        o->methods->event(o, event);
        p = vaGuberGetObjectByUID_Metropolis(parent);
        if (p)
            p->methods->attach(p, o);
        break;
    }

    case 1: {
        int uid;
        u8 a, b;
        Object *o;

        guberEventReadBytes_Metropolis(event, &uid, 4);
        readByte(event, &a);
        readByte(event, &b);
        o = vaGuberGetObjectByUID_Metropolis(uid);
        if (o && (o->id[3] & 15) == 7 && o->state != 2)
            guberMobyApplyMasterGrant_Metropolis(o, a, b);
        break;
    }

    case 2: {
        int uid;
        u8 a, b;
        Object *o;

        guberEventReadBytes_Metropolis(event, &uid, 4);
        readByte(event, &a);
        readByte(event, &b);
        o = vaGuberGetObjectByUID_Metropolis(uid);
        if (o && (o->id[3] & 15) == 7 && o->state != 2)
            guberMobyApplyMasterRelease_Metropolis(o, a, b);
        break;
    }

    case 3: {
        int uid;
        u8 a, b, c;
        Object *o;

        guberEventReadBytes_Metropolis(event, &uid, 4);
        readByte(event, &a);
        readByte(event, &b);
        readByte(event, &c);
        o = vaGuberGetObjectByUID_Metropolis(uid);
        if (o && (o->id[3] & 15) == 7 && o->state != 2)
            guberMobyApplyMasterTransfer_Metropolis(o, a, b, c);
        break;
    }

    case 4: {
        Object *end;
        u8 old, next;
        Object *o;

        readByte(event, &old);
        readByte(event, &next);

        /* Resolve both current and pending ownership across the full pool. */
        o = D_0033FCC8;
        end = o + 512;
        do {
            if (o->active) {
                if (o->owner == old) {
                    o->first = -1;
                    o->second = -1;
                    o->pending = -1;
                    o->dirty = 0;
                    o->changed = 1;
                    o->owner = next;
                } else if (o->pending == old) {
                    o->first = -1;
                    o->second = -1;
                    o->pending = -1;
                }
            }
            o++;
        } while ((int)o < (int)end);
        break;
    }
    }
}
