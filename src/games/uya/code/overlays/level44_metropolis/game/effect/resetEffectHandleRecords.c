// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    unsigned int state;
    int handle;
    unsigned char reserved[0x18];
    unsigned char data[0xA430 - 0x20];
} EffectRecord;

extern EffectRecord D_3A1980[2];
extern int D_00242B88;

void func_00483410(void)
{
    EffectRecord *slot = D_3A1980;
    EffectRecord *end = slot + 2;

    D_00242B88 = 0;
    do {
        slot->handle = -1;
        slot->state = 0;
        slot++;
    } while ((int)slot < (int)end);
}
