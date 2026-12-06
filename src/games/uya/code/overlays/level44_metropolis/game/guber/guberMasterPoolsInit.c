#include "uya_overlay_types.h"

extern void guberMasterPoolInitFamily0_Metropolis(int);
extern void guberMasterPoolInitFamily1_Metropolis(int);
extern void guberMasterPoolInitFamily2_Metropolis(int);
extern void guberMasterPoolInitFamily3_Metropolis(int);
extern void guberMasterPoolInitFamily4_Metropolis(int);
extern void guberMasterPoolInitFamily5_Metropolis(int);
extern void guberMasterPoolInitFamily6_Metropolis(int);
extern void guberMasterPoolInitFamily7_Metropolis(int);

void guberMasterPoolsInit_Metropolis(void)
{
    guberMasterPoolInitFamily0_Metropolis(0);
    guberMasterPoolInitFamily1_Metropolis(1);
    guberMasterPoolInitFamily2_Metropolis(2);
    guberMasterPoolInitFamily3_Metropolis(3);
    guberMasterPoolInitFamily4_Metropolis(4);
    guberMasterPoolInitFamily5_Metropolis(5);
    guberMasterPoolInitFamily6_Metropolis(6);
    guberMasterPoolInitFamily7_Metropolis(7);
}
