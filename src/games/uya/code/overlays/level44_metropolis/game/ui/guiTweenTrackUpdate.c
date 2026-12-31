// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct { float v[4]; } Key;
typedef struct Handler Handler;
typedef struct {
    void *reserved[3];
    void (*apply)(Handler *, void *, Key *, Key *, float);
} Methods;
struct Handler { Methods *methods; };
typedef struct {
    float tangent0, pad[2], tangent1, unused[2], time;
    int direction, repeat;
    float step;
    unsigned char active;
    void *target;
    Key keys[4];
    float times[4];
    Handler *handler;
    int count;
} Track;
extern float guiHermiteInterpolate_Metropolis(float t, float start, float tangent0, float tangent1, float end);
extern void guiTweenTrackSetDirection_Metropolis(void *track, int direction);

void guiTweenTrackUpdate_Metropolis(Track *t, int advance)
{
    int lo, hi;
    float time;
    float clamped;
    float limit;
    int active;
    int i, j;
    float fraction;

    if (!t->active)
        return;

    /* Equality stays active. Only crossing an endpoint stops the track. */
    hi = lo = 0;
    if (t->direction == 1) {
        time = t->time;
        if (advance)
            time += t->step;
        t->time = time;
        limit = 1.0f;
        active = time > limit ? 0 : 1;
        t->active = active;
        if (!(time > limit)) clamped = time;
        else clamped = limit;
        t->time = clamped;
        for (i = 0; i < t->count; i++) {
            if (hi + 1 < t->count && t->times[hi] <= t->time) {
                lo = hi;
                hi++;
            } else break;
        }
    } else {
        time = t->time;
        if (advance)
            time -= t->step;
        t->time = time;
        limit = 0.0f;
        active = time < limit ? 0 : 1;
        t->active = active;
        if (!(time < limit)) clamped = time;
        else clamped = limit;
        t->time = clamped;
        lo = hi = t->count - 1;
        for (j = t->count - 1; j > 0; j--) {
            if (lo - 1 >= 0 && t->time <= t->times[lo]) {
                hi = lo;
                lo--;
            } else break;
        }
    }

    /* Retail assumes two distinct bracketing times. */
    fraction = (t->time - t->times[lo]) / (t->times[hi] - t->times[lo]);
    fraction = guiHermiteInterpolate_Metropolis(fraction, 0.0f, t->tangent0, t->tangent1, 1.0f);
    if (t->target)
        t->handler->methods->apply(t->handler, t->target, &t->keys[lo], &t->keys[hi], fraction);

    if (!t->active) {
        switch (t->repeat) {
        case 0: break;
        case 1:
            guiTweenTrackSetDirection_Metropolis(t, t->direction);
            break;
        case 2:
            t->direction = t->direction == 1 ? -1 : 1;
            guiTweenTrackSetDirection_Metropolis(t, t->direction);
            break;
        }
    }
}
