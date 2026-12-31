// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC95C
typedef struct { char data[32]; } Definition;
typedef struct { char pad[202]; short id; char gap[52]; char *moby; } Record;
extern Definition *D_001DC95C;
extern int D_002481E8;
extern char D_001FE1A0[];
extern int vaSoundPlayFunc_Metropolis(Definition *, int, int, char *, int);
int soundPlayAttachedToMoby_Metropolis(int id, int arg, char *moby, int volume)
{
    int handle;
    if (id >= D_002481E8 || (unsigned)id == 0xffffffffu) return -1;
    handle = vaSoundPlayFunc_Metropolis(D_001DC95C + id, arg, 0, moby + 64, volume);
    if (handle >= 0) {
        Record *r = (Record *)(D_001FE1A0 + handle * 128);
        r->moby = moby;
        r->id = id;
    }
    return handle;
}
