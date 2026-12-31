// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D5F30 D_001DC2F4 D_001DC2F8 D_001DC300 D_001DC304 D_001DC308 D_001DC30C D_001DCD4C

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Guber Guber;
struct Guber {
    u8 pad[20];
    struct { u8 pad[28]; int (*test)(Guber *, int); } *ops;
};
extern signed char *D_001D5F30;
extern u8 *D_001DCD4C;
extern u8 D_001FE1A0[];
extern float D_001DC2F4, D_001DC2F8, D_001DC304;
extern int D_001DC300, D_001DC308, D_001DC30C;
extern void mobyUpdateColorPulse_Metropolis(u8 *, u8 *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern int oClass0cbeGetSlotTeamValue_Metropolis(u8 *);
extern u8 *guberMobyEnsureStatic_Metropolis(u8 *, int, int);
extern void mobyRegisterTrackedMoby_Metropolis(u8 *, int);
extern Guber *vaGuberGetObjectByMoby_Metropolis(u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);
extern void teamDamageObjectiveApplyLocalDamageFeedback_Metropolis(u8 *);
extern int mobyConsumeStateEntryLatch_Metropolis(u8 *);
extern void teamDamageObjectiveSpawnDestroyedBurst_Metropolis(u8 *);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern int randomIntMod_Metropolis(int);
extern void teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(u8 *, float, float, float, float, int, int, int);

void teamDamageObjectiveUpdate_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);

    if (*(u16 *)(obj + 150) < 65535)
        (*(u16 *)(obj + 150))++;
    if (obj[32] != 2)
        mobyUpdateColorPulse_Metropolis(obj, p + 112);

    switch (obj[32]) {
    case 0: {
        int team = -1;
        Guber *g;

        if (!D_001D5F30[400]) {
            vaMobyDeleteFunc_Metropolis(obj);
            return;
        }
        if (*(int *)(p + 140) >= 0)
            team = oClass0cbeGetSlotTeamValue_Metropolis(D_001DCD4C + (*(int *)(p + 140) << 8));
        *(int *)(guberMobyEnsureStatic_Metropolis(obj, -1, 1) + 40) = team;
        *(int *)(p + 136) = team;
        mobyRegisterTrackedMoby_Metropolis(obj, -1);

        g = vaGuberGetObjectByMoby_Metropolis(obj);
        if (g->ops->test(g, 0))
            obj[190] = (obj[190] | 16) & ~8;
        else if (g->ops->test(g, 1))
            obj[190] = (obj[190] | 8) & ~16;
        else
            obj[190] &= ~24;

        *(int *)(p + 144) = 0;
        *(u16 *)(obj + 52) |= 0x4000;
        *(int *)(p + 148) = -1;
        *(float *)(p + 48) = *(short *)(p + 52);
        p[62] = 3;
        p[56] = p[136];
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;
    }

    case 1: {
        int handle = *(int *)(p + 148);
        u8 *sound;

        /* A recycled sound slot can belong to another object. */
        if (handle == -1 ||
            *(u8 **)((sound = (u8 *)(((unsigned)handle << 7) + (unsigned int)D_001FE1A0)) + 220) != obj ||
            !sound[208])
            *(int *)(p + 148) = vaSoundMobyPlayFunc_Metropolis(1, 4, obj);
        teamDamageObjectiveApplyLocalDamageFeedback_Metropolis(obj);
        break;
    }

    case 2:
        if (mobyConsumeStateEntryLatch_Metropolis(obj)) {
            teamDamageObjectiveSpawnDestroyedBurst_Metropolis(obj);
            *(int *)(obj + 152) = 0;
            *(u16 *)(obj + 52) = (*(u16 *)(obj + 52) | 0x41) & ~0x1000;
            soundStopHandlesForOwner_Metropolis(obj, 1);
            *(int *)(p + 132) = D_001DC30C;
        }
        if (!randomIntMod_Metropolis(4) && *(int *)(p + 132) > 0) {
            float scale = *(float *)(obj + 44) / *(float *)(*(u8 **)(obj + 36) + 36);
            teamDamageObjectiveEmitScaledDebrisBursts_Metropolis(
                obj, D_001DC304 * scale, D_001DC2F4 * scale, D_001DC2F8 * scale, scale,
                D_001DC300, 50, D_001DC308);
            (*(int *)(p + 132))--;
        }
        break;
    }
}
