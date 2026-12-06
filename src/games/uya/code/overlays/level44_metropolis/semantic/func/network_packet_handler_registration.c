/* Network packet-handler table registration.
 * Task 13 semantic reconstruction -- not linked.
 */

typedef int (*NetworkPacketHandler)(void);

extern NetworkPacketHandler playerState1cPacketHandler_Metropolis;
extern NetworkPacketHandler vehicleWeaponNetEventPacketHandler_Metropolis;
extern NetworkPacketHandler vehicleChildTransformPacketHandler_Metropolis;
extern NetworkPacketHandler forwarded0cPacketHandler_Metropolis;
extern NetworkPacketHandler forwarded68PacketHandler_Metropolis;
extern NetworkPacketHandler family2ObjectPacketHandler_Metropolis;
extern NetworkPacketHandler playerObjectCompressedPosePacketHandler_Metropolis;
extern NetworkPacketHandler playerObjectState20PacketHandler_Metropolis;
extern NetworkPacketHandler mobyPVarWordPacketHandler_Metropolis;
extern NetworkPacketHandler playerWeaponStatePacketHandler_Metropolis;
extern NetworkPacketHandler guberEventPacketHandler_Metropolis;
extern NetworkPacketHandler playerFeedbackPacketHandler_Metropolis;

extern int networkReceivePlayerState1cPacket_Metropolis(void);
extern int networkReceiveVehicleWeaponNetEventPacket_Metropolis(void);
extern int vehicleChildReceiveTransformPacket_Metropolis(void);
extern int networkReceiveForwarded0cPacket_Metropolis(void);
extern int networkReceiveForwarded68Packet_Metropolis(void);
extern int networkReceiveFamily2ObjectPacket_Metropolis(void);
extern int networkReceivePlayerObjectCompressedPosePacket_Metropolis(void);
extern int networkReceivePlayerObjectState20Packet_Metropolis(void);
extern int networkReceiveMobyPVarWordPacket_Metropolis(void);
extern int networkReceivePlayerWeaponStatePacket_Metropolis(void);
extern int networkReceiveGuberEventPacket_Metropolis(void);
extern int networkReceivePlayerFeedbackPacket_Metropolis(void);

/* networkRegisterPacketHandlers  50 instructions
 * contract : install twelve overlay receive callbacks in the shared packet table
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : four slots in the surrounding sixteen-entry table are deliberately
 *            untouched rather than cleared or assigned
 *
 * The retail stores target offsets 0x00, 0x04, 0x0c, 0x10, 0x14, 0x1c,
 * 0x24, 0x28, 0x2c, 0x30, 0x38, and 0x3c from 0x240768.  This order is not
 * the callbacks' address order and leaves offsets 0x08, 0x18, 0x20, and 0x34
 * under the ownership of other packet families.
 */
void networkRegisterPacketHandlers_Metropolis(void)
{
    playerState1cPacketHandler_Metropolis =
        networkReceivePlayerState1cPacket_Metropolis;
    vehicleWeaponNetEventPacketHandler_Metropolis =
        networkReceiveVehicleWeaponNetEventPacket_Metropolis;
    vehicleChildTransformPacketHandler_Metropolis =
        vehicleChildReceiveTransformPacket_Metropolis;
    forwarded0cPacketHandler_Metropolis =
        networkReceiveForwarded0cPacket_Metropolis;
    forwarded68PacketHandler_Metropolis =
        networkReceiveForwarded68Packet_Metropolis;
    family2ObjectPacketHandler_Metropolis =
        networkReceiveFamily2ObjectPacket_Metropolis;
    playerObjectCompressedPosePacketHandler_Metropolis =
        networkReceivePlayerObjectCompressedPosePacket_Metropolis;
    playerObjectState20PacketHandler_Metropolis =
        networkReceivePlayerObjectState20Packet_Metropolis;
    mobyPVarWordPacketHandler_Metropolis =
        networkReceiveMobyPVarWordPacket_Metropolis;
    playerWeaponStatePacketHandler_Metropolis =
        networkReceivePlayerWeaponStatePacket_Metropolis;
    guberEventPacketHandler_Metropolis =
        networkReceiveGuberEventPacket_Metropolis;
    playerFeedbackPacketHandler_Metropolis =
        networkReceivePlayerFeedbackPacket_Metropolis;
}
