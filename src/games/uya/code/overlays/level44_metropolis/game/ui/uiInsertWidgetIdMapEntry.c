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
extern int uiFindWidgetIdMapEntry_Metropolis(WidgetMap*, unsigned int);

int uiInsertWidgetIdMapEntry_Metropolis(WidgetMap* map, unsigned int id, void* val) {
    if (map->count < 1024 && uiFindWidgetIdMapEntry_Metropolis(map, id) == 0) {
        int i = 0;
        do {
            int idx = ((id & 0x3ff) + ((id % 1023U) + 1) * i) & 0x3ff;
            if (map->entries[idx].ptr == 0 || map->entries[idx].ptr == &D_00249A5A) {
                map->entries[idx].ptr = val;
                map->entries[idx].id = id;
                map->count++;
                return 1;
            }
            i++;
        } while (i < 1024);
    }
    return 0;
}
