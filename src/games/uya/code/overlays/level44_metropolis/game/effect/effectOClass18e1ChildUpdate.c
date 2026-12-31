// shelf-compile-profile: g8_opt_stack_vu0_nogcse_ps2eeas

typedef unsigned char u8;
extern void mobyAnimBlendToSequence_Metropolis(u8 *, int, int, int);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern void mobyRefreshTransformBoundsOnly_Metropolis(u8 *);

static inline void changeState(u8 *obj, int next)
{
    if (obj[67] != next)
        mobyAnimBlendToSequence_Metropolis(obj, next, 0, 10);
    obj[32] = next;
}

void effectOClass18e1ChildUpdate_Metropolis(u8 *obj)
{
    u8 **state;
    u8 *parent;
    u8 *data;

    if (!obj)
        return;
    state = *(u8 ***)(obj + 104);
    if (!state)
        return;

    parent = state[0];
    if (!parent || *(short *)(parent + 170) != 0x18df || parent[32] == 254 || parent[32] == 253)
        goto remove;
    data = *(u8 **)(parent + 104);
    if (*(u8 **)(data + 20) != obj)
        goto remove;
    if (!*(int *)(data + 36))
        return;

    switch (obj[32]) {
    case 0:
        if (obj[96] & 2) {
            changeState(obj, 1);
            *(float *)(obj + 72) = 1.0f;
        }
        break;
    case 1:
        if (parent[32] == 2) {
            changeState(obj, 3);
            *(float *)(obj + 72) = 1.0f;
        } else if (parent[32] == 8) {
            changeState(obj, 2);
            *(float *)(obj + 72) = 1.0f;
        }
        break;
    case 2:
        if (obj[96] & 2) {
remove:
            vaMobyDeleteFunc_Metropolis(obj);
            return;
        }
        break;
    case 3:
        if (obj[96] & 2)
            changeState(obj, 4);
        break;
    case 4:
        if ((unsigned)(parent[32] - 3) < 3)
            changeState(obj, 5);
        break;
    case 5:
        if (obj[96] & 2)
            *(float *)(obj + 72) = 0.0f;
        if ((unsigned)(state[0][32] - 6) < 2) {
            *(float *)(obj + 72) = 1.0f;
            changeState(obj, 7);
        }
        break;
    case 6:
        break;
    case 7:
        if (!(obj[96] & 2))
            break;
        /* Fall through to restart the idle animation. */
    default:
        changeState(obj, 1);
        break;
    }
    mobyRefreshTransformBoundsOnly_Metropolis(obj);
}
