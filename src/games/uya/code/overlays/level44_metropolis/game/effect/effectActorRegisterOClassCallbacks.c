/* shelf-compile-profile: shared */

struct Family2ObjectCallbackEntry_Metropolis {
    int f00;
    int f04;
    int f08;
    int f0c;
};

extern struct Family2ObjectCallbackEntry_Metropolis g_family2ObjectClassCallbackTable_Metropolis[10];

int effectActorRegisterOClassCallbacks_Metropolis(int oclass, int a1, int a2, int a3) {
    int freeSlot = -1;
    int i;
    for (i = 0; i < 10; i++) {
        if (g_family2ObjectClassCallbackTable_Metropolis[i].f00 == oclass) {
            return 2;
        }
        if (freeSlot == -1 && g_family2ObjectClassCallbackTable_Metropolis[i].f00 == 0) {
            freeSlot = i;
        }
    }
    if (freeSlot == -1) {
        return -1;
    }
    g_family2ObjectClassCallbackTable_Metropolis[freeSlot].f00 = oclass;
    g_family2ObjectClassCallbackTable_Metropolis[freeSlot].f0c = a3;
    g_family2ObjectClassCallbackTable_Metropolis[freeSlot].f08 = a2;
    g_family2ObjectClassCallbackTable_Metropolis[freeSlot].f04 = a1;
    return 1;
}
