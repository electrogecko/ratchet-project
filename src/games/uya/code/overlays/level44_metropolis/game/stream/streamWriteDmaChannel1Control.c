/* shelf-compile-profile: opt_stack */
typedef unsigned int u32;

extern void func_12CD60(void);
extern void func_12CDB0(void);

void streamWriteDmaChannel1Control_Metropolis(u32 val) {
    func_12CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = val;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    func_12CDB0();
}
