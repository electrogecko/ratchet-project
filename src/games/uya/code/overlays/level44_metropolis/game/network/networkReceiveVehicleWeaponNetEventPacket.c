/* shelf-compile-profile: shared */

struct VehicleWeaponNetEventPacket {
    int pad[3];
    int f0c;
    int f10;
    int f14;
    int f18;
    unsigned char f1c;
    unsigned char pad2[3];
};

extern void memCopy_Metropolis(void *, void *, int);
extern void mineShotHandleVehicleWeaponEvent0d_Metropolis(void *);
extern void vehicleWeaponNetEventCreate_Metropolis(int, int, int, int, int, int, int, void *);

int networkReceiveVehicleWeaponNetEventPacket_Metropolis(int a0, int a1, int a2, void *src)
{
    struct VehicleWeaponNetEventPacket pkt;

    memCopy_Metropolis(&pkt, src, 32);
    if (pkt.f1c == 13)
    {
        mineShotHandleVehicleWeaponEvent0d_Metropolis(&pkt);
    }
    else
    {
        vehicleWeaponNetEventCreate_Metropolis(pkt.f10, pkt.f14, pkt.f1c, 0, pkt.f18, pkt.f0c, 0, &pkt);
    }
    return 32;
}
