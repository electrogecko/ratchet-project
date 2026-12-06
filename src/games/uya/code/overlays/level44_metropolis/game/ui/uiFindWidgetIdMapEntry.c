/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int id;
    void* ptr;
} MapEntry;

typedef struct {
    int unk00;
    int count;
    MapEntry entries[1024];
} WidgetMap;

extern char D_00249A5A;

void* uiFindWidgetIdMapEntry_Metropolis(WidgetMap* map, unsigned int id) {
    int i = 0;
    do {
        int idx = ((id & 0x3ff) + ((id % 1023U) + 1) * i) & 0x3ff;
        void* p = map->entries[idx].ptr;
        if (p == 0) {
            return 0;
        }
        if (map->entries[idx].id == id) {
            if (p != &D_00249A5A) {
                return p;
            }
        }
        i++;
    } while (i < 1024);
    return 0;
}
