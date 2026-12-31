// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long Arg;

typedef struct {
    unsigned handle;
    short track, volume, flags, state, requested, timer;
} Slot;

typedef void (*Callback)(void);

extern void func_00487B30(void);
extern void func_00487B48(void);
extern void func_00487AF0(void);
extern void func_004878E8(void);
extern void func_193E88(unsigned);
extern void func_194948(unsigned);
extern int vaFastDecTimeShort_Metropolis(short *);
extern void func_194978(unsigned);
extern void func_1949A8(unsigned, Callback, Arg);
extern void func_1949D8(unsigned, Callback, Arg);
extern void func_193F70(unsigned, Callback, Arg);
extern void func_194A08(unsigned, Callback, Arg);

void trackTickStreamSlot_Metropolis(Slot *slot)
{
    if (slot->state != 9 && slot->handle && slot->handle != 0xffffffffu) {
        if (slot->state == 5) {
            if (slot->handle) {
                func_193E88(slot->handle);
                slot->state = 6;
            } else
                slot->state = 0;
        } else if (slot->state == 6 && !slot->handle)
            slot->state = 0;

        if (slot->handle) {
            if (slot->requested & 0x8000) {
                if (!(slot->state & 0x8000)) {
                    func_194948(slot->handle);
                    slot->state |= 0x8000;
                }
                if (vaFastDecTimeShort_Metropolis(&slot->timer) == 2)
                    slot->requested = 4;
            } else if (slot->state & 0x8000) {
                func_194978(slot->handle);
                slot->state ^= 0x8000;
            }

            if (!(slot->state & 0x8000)) {
                if (slot->state != 1 && slot->state != 8 && slot->state != 9) {
                    if (slot->state != 2 && slot->state != 3) {
                        unsigned handle = slot->handle;
                        /* Publish the pending handle before dispatching callbacks. */
                        slot->handle = 0xffffffffu;
                        func_1949A8(handle, func_00487B30, (unsigned)slot);
                        func_1949D8(handle, func_00487B48, (unsigned)slot);
                        func_193F70(handle, func_00487AF0, (unsigned)slot);
                    } else if (slot->handle != 0xffffffffu && slot->state == 2)
                        func_194A08(slot->handle, func_004878E8, (unsigned)slot);
                }
            }
        }
    } else if (slot->state == 7 || !slot->handle)
        slot->state = 0;

    if (!slot->state)
        slot->track = -1;
}
