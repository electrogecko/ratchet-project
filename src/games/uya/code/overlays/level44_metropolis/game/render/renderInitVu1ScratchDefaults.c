/* shelf-compile-profile: opt_stack */
typedef unsigned long u64;
extern u64 D_00228708[3];

void renderInitVu1ScratchDefaults_Metropolis(void) {
    *(volatile u64 *)0x120000e0 = 0;
    *(volatile u64 *)0x12000000 = 0xffa1;
    *(volatile u64 *)0x12000020 = D_00228708[0];
    *(volatile u64 *)0x12000070 = D_00228708[1];
    *(volatile u64 *)0x12000090 = D_00228708[1];
    *(volatile u64 *)0x12000080 = D_00228708[2];
    *(volatile u64 *)0x120000a0 = D_00228708[2];
    *(volatile u64 *)0x120000d0 = 0;
}
