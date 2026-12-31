// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
struct Stream
{
    char pad0[0x48];
    int f48;
};

struct DmaReq
{
    int f0;
    int f4;
    void *dst;
    int fC;
};

extern void func_1264E0(int);
extern int func_00126620(struct DmaReq *, int);
extern int func_00126600(int);
extern void func_00194EB8(void *, int);

void streamDmaKickAndFlush_Metropolis(struct Stream *s, int a1, void *a2, int a3)
{
    struct DmaReq req;
    int id;
    func_1264E0(0);
    req.f0 = a1;
    req.f4 = s->f48;
    req.dst = a2;
    req.fC = 0;
    do
    {
        id = func_00126620(&req, 1);
    } while (id == 0);
    while (func_00126600(id) >= 0)
    {
    }
    func_00194EB8(a2, a3);
}
