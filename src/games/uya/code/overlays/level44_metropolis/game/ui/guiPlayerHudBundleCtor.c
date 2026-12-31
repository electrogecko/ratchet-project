// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern void *guiAnimImageBehaviorCtor_Metropolis(void *obj);
extern void *guiHudTextBehaviorCtor_Metropolis(void *obj);
extern void *guiHudIconBehaviorCtor_Metropolis(void *obj);
extern void *guiTweenTrackClearKeyframes_Metropolis(void *obj);
extern void *guiBehaviorHeaderInit_Metropolis(void *obj);

extern char D_2452F8[4], D_2452E0[4];

void *guiPlayerHudBundleCtor_Metropolis(unsigned char *obj)
{
    unsigned char *p;
    int i;

    guiAnimImageBehaviorCtor_Metropolis(obj + 0);
    guiAnimImageBehaviorCtor_Metropolis(obj + 60);
    guiAnimImageBehaviorCtor_Metropolis(obj + 120);
    guiHudTextBehaviorCtor_Metropolis(obj + 208);
    guiHudIconBehaviorCtor_Metropolis(obj + 272);
    guiAnimImageBehaviorCtor_Metropolis(obj + 320);
    guiAnimImageBehaviorCtor_Metropolis(obj + 380);
    guiHudTextBehaviorCtor_Metropolis(obj + 464);
    guiHudIconBehaviorCtor_Metropolis(obj + 528);
    guiAnimImageBehaviorCtor_Metropolis(obj + 580);
    guiAnimImageBehaviorCtor_Metropolis(obj + 640);

    p = obj + 700;
    for (i = 7; i != -1; i--, p += 60)
        guiAnimImageBehaviorCtor_Metropolis(p);
    guiAnimImageBehaviorCtor_Metropolis(obj + 1180);
    guiAnimImageBehaviorCtor_Metropolis(obj + 1240);
    guiAnimImageBehaviorCtor_Metropolis(obj + 1300);
    guiAnimImageBehaviorCtor_Metropolis(obj + 1360);
    guiAnimImageBehaviorCtor_Metropolis(obj + 1420);
    guiHudIconBehaviorCtor_Metropolis(obj + 1480);
    guiHudIconBehaviorCtor_Metropolis(obj + 1528);
    guiAnimImageBehaviorCtor_Metropolis(obj + 1576);

    p = obj + 1636;
    for (i = 7; i != -1; i--, p += 48)
        guiHudIconBehaviorCtor_Metropolis(p);

    guiTweenTrackClearKeyframes_Metropolis(obj + 2024);
    guiTweenTrackClearKeyframes_Metropolis(obj + 2160);
    guiTweenTrackClearKeyframes_Metropolis(obj + 2296);
    guiTweenTrackClearKeyframes_Metropolis(obj + 2432);
    guiTweenTrackClearKeyframes_Metropolis(obj + 2568);
    guiTweenTrackClearKeyframes_Metropolis(obj + 2704);

    /* Replace the two base behavior headers with the derived tables. */
    guiBehaviorHeaderInit_Metropolis(obj + 2840);
    *(char **)(obj + 2840) = D_2452F8;
    guiBehaviorHeaderInit_Metropolis(obj + 2844);
    *(char **)(obj + 2844) = D_2452E0;
    return obj;
}
