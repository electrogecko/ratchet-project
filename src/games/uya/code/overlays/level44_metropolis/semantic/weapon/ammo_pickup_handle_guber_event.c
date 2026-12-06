/* Ammo-pickup grant/reset guber-event handler.
 * Task 13 semantic reconstruction -- not linked. UI formatting stays external.
 */
#include "uya_overlay_types.h"

typedef struct AmmoPickupGuberEvent {
    unsigned int header;
} GuberEvent;

typedef struct Player Player;

extern unsigned char g_obfStoreB[];                            /* 0x3a1200 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[]; /* 0x3a1201 */
extern unsigned char vaWeaponsPvar_Metropolis[];               /* 0x3ba090 */
extern unsigned int vaGSFrame_Metropolis;                      /* 0x248048 */
extern int g_localHostId;                                      /* 0x1a5e58 */
extern int g_matchCurrentTick;                                 /* 0x1a5f78 */

extern void guberEventReadBytes_Metropolis(GuberEvent *event, void *out, int size);
extern Player *vaFindPlayerByHandle_Metropolis(int handle);
extern void vaSoundPlayByOClassFunc_Metropolis(
    int sound, int flags, Moby *moby, int oClass);
extern int ammoPickupSkipsWeaponGrant_Metropolis(void *pickup);
extern void vaGiveWeaponFunc_Metropolis(void *inventory, int weaponId, int mode);
extern int playerHasWeaponUpgradeBit_Metropolis(const void *player, int weaponId);
extern int playerStateEventBitIsSet_Metropolis(Player *player, int eventId);
extern void playerQueueStateEventNotification_Metropolis(Player *player, int eventId);
extern void uiFormatTextWidgetStringWrapper_Metropolis(
    int value, int weaponId, int mode, unsigned int localPlayerIndex);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);

#define APG_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define APG_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define APG_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define APG_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))

#define STORE_B_STRIDE 209u
#define STORE_B_MODULUS 418u
#define AMMO_FIELD_BASE 0x1A52
#define WEAPON_ROW_SIZE 0x80

static unsigned short ammoPickupDecodeGuardedAmmo(const unsigned char *field)
{
    unsigned char bytes[8];
    unsigned int marker = *field;
    unsigned int address;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int high;
    int i;
    int step;

    if (marker == 0)
        return 0;
    address = (unsigned int)(field - (const unsigned char *)0);
    row = (address - marker) & 7u;
    for (i = 0, step = 0; step < 24; ++i, step += 3) {
        bytes[i] = vaPlayerObfuscateWeaponAddr_Metropolis[
            ((row + (unsigned int)step) & 7u) * STORE_B_STRIDE + marker];
    }
    key = *(unsigned int *)&bytes[0] ^ address;
    value = *(unsigned int *)&bytes[4] ^ key;
    high = value >> 16;
    return (unsigned short)(high / (((value ^ high) << 16) + 1u));
}

static void ammoPickupEncodeGuardedAmmo(
    unsigned char *field, unsigned short value)
{
    unsigned char bytes[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreB[0];
    } else {
        unsigned char old = *field;
        *field = vaPlayerObfuscateWeaponAddr_Metropolis[0];
        vaPlayerObfuscateWeaponAddr_Metropolis[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreB[
        ((address * vaGSFrame_Metropolis) % STORE_B_MODULUS) * 4u];
    *(unsigned int *)&bytes[0] = address ^ key;
    *(unsigned int *)&bytes[4] =
        (((unsigned int)value << 16) | value) ^ key;
    row = (address - marker) & 7u;
    for (i = 0, step = 0; step < 24; ++i, step += 3) {
        vaPlayerObfuscateWeaponAddr_Metropolis[
            ((row + (unsigned int)step) & 7u) * STORE_B_STRIDE + marker] =
                bytes[i];
    }
}

static int ammoPickupWeaponRow(const unsigned char *player, int weaponId)
{
    if (playerHasWeaponUpgradeBit_Metropolis(player, weaponId))
        return *(signed char *)&vaWeaponsPvar_Metropolis[
            weaponId * WEAPON_ROW_SIZE + 0x21];
    return weaponId;
}

/* ammoPickupHandleGuberEvent_Metropolis  432 instructions
 * contract : consume pickup/reset events, grant the weapon when permitted,
 *            replace or add guarded ammo, and notify an active player
 * confidence: high
 *                    writer, whose bytewise table traffic is compiler-hostile
 * matchable: NO -- retail inlines both Store-B gather/divide and marker-rotating
 *                    writer, whose bytewise table traffic is compiler-hostile
 * risks    : player handle, weapon row/remap, ammo marker/table, and UI-local
 *            player index are trusted; Store-B division can still trap on corruption
 */
void ammoPickupHandleGuberEvent_Metropolis(Moby *moby, GuberEvent *event)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int type = event->header & 0xFu;

    if (type == 0) {
        int handle;
        Player *player;
        guberEventReadBytes_Metropolis(event, &handle, 4);
        player = vaFindPlayerByHandle_Metropolis(handle);
        if (player != 0) {
            unsigned char *playerBytes = (unsigned char *)player;
            int weaponId = APG_I32(pvars, 0x10);
            unsigned char *field = playerBytes + AMMO_FIELD_BASE + weaponId;
            int row;
            unsigned short capacity;

            if ((APG_U32(playerBytes, 0x00) >> 28) == (unsigned int)g_localHostId)
                vaSoundPlayByOClassFunc_Metropolis(0, 0, moby, 0x189C);
            if (ammoPickupSkipsWeaponGrant_Metropolis(moby) == 0)
                vaGiveWeaponFunc_Metropolis(playerBytes + 0x1A40, weaponId, 0);

            if (APG_I32(pvars, 0x1C) == 0) {
                (void)playerHasWeaponUpgradeBit_Metropolis(player, weaponId);
                (void)ammoPickupDecodeGuardedAmmo(field);
                row = ammoPickupWeaponRow(playerBytes, weaponId);
                capacity = *(unsigned short *)&vaWeaponsPvar_Metropolis[
                    row * WEAPON_ROW_SIZE + 0x1E];
                ammoPickupEncodeGuardedAmmo(field, capacity);
            } else {
                int ammo = (short)(ammoPickupDecodeGuardedAmmo(field) +
                                   APG_I16(pvars, 0x1C));
                row = ammoPickupWeaponRow(playerBytes, weaponId);
                capacity = *(unsigned short *)&vaWeaponsPvar_Metropolis[
                    row * WEAPON_ROW_SIZE + 0x1E];
                if (ammo > (int)(short)capacity)
                    ammo = (short)capacity;
                ammoPickupEncodeGuardedAmmo(field, (unsigned short)ammo);
            }

            if (APG_U8(playerBytes, 0x1A14) != 0) {
                row = ammoPickupWeaponRow(playerBytes, weaponId);
                if (!playerStateEventBitIsSet_Metropolis(player, 0x16)) {
                    playerQueueStateEventNotification_Metropolis(player, 0x16);
                } else {
                    uiFormatTextWidgetStringWrapper_Metropolis(
                        APG_I16(vaWeaponsPvar_Metropolis,
                                row * WEAPON_ROW_SIZE + 0x14),
                        weaponId, -1, APG_U8(playerBytes, 0x24C9));
                }
            }
        }
        APG_I32(pvars, 0x18) = g_matchCurrentTick;
        APG_I32(pvars, 0x04) = handle;
        mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
    } else if (type == 1) {
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }
}
