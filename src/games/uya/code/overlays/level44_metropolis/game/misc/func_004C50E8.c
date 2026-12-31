// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8

typedef struct Key {
    struct Key *next;
    int pad;
    float time, value[4];
} Key;
typedef struct {
    int pad[3];
    Key *head;
    unsigned count;
    volatile int mode;
} Track;
typedef struct {
    int pad[2];
    Track *track;
} Control;

void func_004C50E8(Control *control, float *out, float time)
{
    register Track *initial __asm__("$6") = control->track;
    register unsigned count __asm__("$7") = initial->count;
    register Track *track __asm__("$8");
    Key *first, *last;
    unsigned i;

    if (!count)
        return;
    if (count == 1) {
        out[0] = control->track->head->value[0];
        out[1] = control->track->head->value[1];
        out[2] = control->track->head->value[2];
        out[3] = control->track->head->value[3];
        return;
    }

    first = last = initial->head;
    track = initial;
    for (i = 0; i < count; i++) {
        if (last->next && last->time <= time) {
            first = last;
            last = last->next;
        } else {
            break;
        }
    }

    /* Retail computes the blend before checking mode, even for a zero interval. */
    {
        register float start __asm__("$f0") = first->time;
        register float end __asm__("$f1") = last->time;
        end -= start;
        time = (time - start) / end;
    }
    {
        register int mode __asm__("$2") = track->mode;
        if (mode < 0)
            return;
        if (mode < 2) {
            out[0] = (1.0f - time) * first->value[0] + time * last->value[0];
            out[1] = (1.0f - time) * first->value[1] + time * last->value[1];
            out[2] = (1.0f - time) * first->value[2] + time * last->value[2];
            out[3] = (1.0f - time) * first->value[3] + time * last->value[3];
        }
    }
}
