// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct { int id; void *data; } Entry;
typedef struct { int pad[6], count; Entry entries[1]; } Resource;
void *guiFindWidgetAnimResource_Metropolis(Resource *r, int id)
{
    int i, count = r->count;
    Entry *entries = r->entries;
    void *result = 0;
    for (i = 0; i < count; ++i) {
        if (entries[i].id == id) {
            result = entries[i].data;
            break;
        }
    }
    return result;
}
