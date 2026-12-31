typedef struct {
    int uid, owner, state;
    char pad[12];
    void *moby;
    int pad1;
    void (*update)(void *);
    int deadline, pad2;
    unsigned char active, pad3[3];
    int last, master;
    char pad4[12];
    int host, target, pending;
    unsigned char flags, generation, pad5[2];
} Object;

typedef void (*Method)(void *, int);
extern int D_001A5E50[], D_001DAC44, *D_002412A0, D_002412AC;
extern float D_001DAC48;
extern Method *vaGetMobyFunctions_Metropolis(void *);
extern int guberMobyChooseSeededMaster_Metropolis(Object *);
extern int guberMobyChooseNextMaster_Metropolis(Object *, float *, float *);
extern void guberMobyQueueMasterGrant_Metropolis(Object *, int, int, int);
extern void guberMobyQueueMasterRelease_Metropolis(Object *, int, int);
extern void guberMobyQueueMasterTransfer_Metropolis(Object *, int, int, int);

void guberMobyUpdateMasterMigration_Metropolis(Object *obj)
{
    float next, current;
    int candidate;
    unsigned char check;

    if (!obj->moby)
        return;

    if (obj->deadline >= 0 && D_001A5E50[74] >= obj->deadline) {
        obj->deadline = -1;
        vaGetMobyFunctions_Metropolis(obj->moby)[5](obj->moby, 0);
    }
    if (obj->update)
        obj->update(obj->moby);

    if (!obj->active || obj->state == 2 || D_001A5E50[74] <= D_001DAC44 + 3000)
        return;
    if (obj->host == -1)
        obj->host = guberMobyChooseSeededMaster_Metropolis(obj);

    check = 1;
    if (*D_002412A0 >= 3)
        check = !((((int)obj->moby >> 8) ^ D_002412AC) & 15);
    if (!check || obj->host != D_001A5E50[2])
        return;
    if (obj->last + 3000 >= D_001A5E50[74] && obj->target != -1)
        return;

    candidate = guberMobyChooseNextMaster_Metropolis(obj, &next, &current);

    if (obj->target == -1 && candidate != -1) {
        guberMobyQueueMasterGrant_Metropolis(obj, candidate, obj->generation, (unsigned char)D_001A5E50[2]);
        obj->generation++;
        obj->target = candidate;
        obj->pending = -1;
    } else if (obj->target != -1 && candidate == -1) {
        guberMobyQueueMasterRelease_Metropolis(obj, obj->generation, (unsigned char)D_001A5E50[2]);
        obj->generation++;
        obj->target = candidate;
        obj->pending = -1;
    } else if (obj->target != candidate && obj->target != -1 && candidate != -1 &&
               current > D_001DAC48 && (next < D_001DAC48 || next < current * 0.5f)) {
        guberMobyQueueMasterTransfer_Metropolis(obj, candidate, obj->generation, (unsigned char)D_001A5E50[2]);
        obj->generation++;
        obj->pending = obj->target;
        obj->target = candidate;
    }
}
