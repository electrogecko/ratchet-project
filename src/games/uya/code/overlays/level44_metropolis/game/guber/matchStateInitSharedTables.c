// shelf-compile-profile: g8_opt_stack_eeas_loop6_transfer_g1

typedef struct {
    int pad[16], active[8], id[8], local[2], team[8], extra[8], side[8], health[8];
    int reserved[24], count;
} Players;

typedef struct {
    int slots[64], pad, status, limit;
} Table;

extern struct {
    int key, owner, pad, time, target, flags;
    short pairs[8][2];
    char a[8], b[8], c[8], d[8];
    int result[8];
    char data[288];
    short values[8];
    int value;
    char skip[12];
    int rest[12]; /* Three reset fields spaced five words apart. */
    int timers[2], used, count, final[2];
    int x, y, z;
    Players *players;
    void *context;
    Table *table;
} D_0034F2E0;
extern char D_001A5E50[];
extern int D_00249620, D_0024145C;
extern void func_11D534(void *, int, int);

#define state D_0034F2E0

void matchStateInitSharedTables_Metropolis(int key, Players *players, void *context, Table *table)
{
    int entry, row, idIndex, pair, slot, player;
    int count, limit, level;

    state.key = key;
    state.owner = -1;
    state.target = -1;
    state.value = 0;
    state.timers[0] = 0;
    state.timers[1] = 0;
    state.time = 0;
    state.flags = 0;
    state.used = 0;
    state.count = 0;
    D_00249620 = 0;

    for (row = 2; row >= 0; --row)
        state.rest[row * 5] = 0;
    for (idIndex = 0; idIndex < 8; ++idIndex)
        if (players->id[idIndex] != -1)
            ++state.count;
    for (pair = 1; pair >= 0; --pair)
        state.final[pair] = 0;
    for (slot = 0; slot < 8; ++slot) {
        state.pairs[slot][0] = 0;
        state.pairs[slot][1] = 0;
        state.result[slot] = 0;
        state.a[slot] = 0;
        state.b[slot] = 0;
        state.c[slot] = 0;
        state.d[slot] = 0;
        state.values[slot] = 0;
    }

    D_001A5E50[184] = 0;
    state.x = 0;
    state.y = 0;
    state.z = 0;
    func_11D534(state.data, 0, 288);

    state.players = players;
    state.context = context;
    state.table = table;
    for (player = 0; player < 8; ++player) {
        state.players->team[player] = 6;
        state.players->extra[player] = -1;
        state.players->health[player] = 100;
        if (state.players->active[player] != -1)
            ++state.players->count;
    }

    state.players->team[state.players->local[0]] = 0;
    state.players->side[state.players->local[0]] = 0;
    state.players->health[state.players->local[0]] = 100;
    state.players->team[state.players->local[1]] = 1;
    state.players->side[state.players->local[1]] = 1;
    state.players->health[state.players->local[1]] = 100;

    state.table->status = 0;
    limit = 8;
    if (limit >= state.table->limit) {
        level = D_0024145C;
        count = 0;
        for (entry = 0; entry < 64; ++entry)
            if (state.table->slots[entry] != -1)
                ++count;

        if ((unsigned)(level - 46) < 4)
            limit = 4;
        {
            int value = (int)(count * 0.33f);
            state.table->limit = value > limit ? value : limit;
        }
    }
}
