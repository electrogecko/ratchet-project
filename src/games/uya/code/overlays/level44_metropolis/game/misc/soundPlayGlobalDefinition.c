// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct {char data[32];} Definition;
typedef struct {char pad[202]; short id; char rest[16]; int owner;} Record;
extern Definition *D_002481EC;
extern int D_00242A98;
extern char D_001FE1A0[];
extern int vaSoundPlayFunc_Metropolis(Definition *, int, int, int, int);

int soundPlayGlobalDefinition_Metropolis(int id, int arg, int owner)
{
    int handle;
    if (!D_002481EC) return -1;
    if (id >= D_00242A98) return -1;
    handle = vaSoundPlayFunc_Metropolis(D_002481EC + id, arg, owner, 0, 1024);
    if (handle >= 0) {
        Record *record = (Record *)(D_001FE1A0 + handle * 128);
        record->owner = owner;
        record->id = id;
    }
    return handle;
}
