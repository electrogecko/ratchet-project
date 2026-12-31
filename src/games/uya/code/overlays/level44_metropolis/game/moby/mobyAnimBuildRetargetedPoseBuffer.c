// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned int Joint __attribute__((mode(DI)));
typedef struct {
    short pad[3], quadwords;
    short offset, count, offset2, count2;
    Joint joints[0];
} Pose;
typedef struct { u8 pad[28]; Pose *frames[0]; } Sequence;
typedef struct {
    u8 pad[8], count, reserved[19];
    u8 *map;
    u8 storage[40];
    Sequence *sequences[0];
} Model;
typedef struct { u8 pad[20]; Model *target, *source; } Binding;
extern void memClearBlock16_Metropolis(void *, unsigned int);
extern void memCopy_Metropolis(void *, const void *, int);
extern void func_1264E0(int);

void mobyAnimBuildRetargetedPoseBuffer_Metropolis(Binding *binding, int seq, int frame, Pose *out)
{
    int target = binding->target->count;
    int source = binding->source->count;
    Pose *in = binding->source->sequences[seq]->frames[frame];
    Joint *tail;
    register int offset __asm__("$7");
    int bytes;
    int count;
    u8 *map;
    Joint *joint;
    Joint *last;
    int i;

    memClearBlock16_Metropolis(out, ((target + 3) * 8) & 0xff0);
    out->quadwords = (target + in->count + in->count2 + 1) >> 1;
    offset = target * 8;
    out->offset = offset;
    count = (unsigned short)in->count;
    out->count = count;
    out->offset2 = (count + target) * 8;
    out->count2 = in->count2;
    tail = in->joints + source;
    bytes = in->quadwords * 16 - source * 8;
    if (bytes)
        memCopy_Metropolis((u8 *)out->joints + offset, tail, bytes);

    /* Skip the four-byte map header and scatter the packed joint records. */
    map = binding->source->map + 4;
    joint = in->joints;
    if (source) {
        i = source;
        do {
            *(Joint *)((*map++ << 3) + (unsigned int)out + 16) = *joint++;
        } while (--i);
    }

    /* A zero final record needs the retail fallback marker. */
    last = (Joint *)((u8 *)out + out->quadwords * 16);
    if (!*last)
        *last = 1;
    func_1264E0(0);
}
