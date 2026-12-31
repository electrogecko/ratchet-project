// shelf-compile-profile: g8_ps2eeas

typedef struct {
    unsigned char pad0[0x1FC0];
    float arr[32];
    unsigned char pad2040[0x300];
    int head;
    int count;
} HistoryBuffer;

float func_004F5668(HistoryBuffer *s, int a1)
{
    int cur = s->count;
    int v;
    if (a1 >= 0x20) a1 = 0x1F;
    if (cur < a1) a1 = cur;
    v = s->head - a1 + 0x1F;
    return s->arr[v % 32];
}
