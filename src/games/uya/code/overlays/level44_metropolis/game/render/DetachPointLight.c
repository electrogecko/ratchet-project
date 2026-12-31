// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    short tie, ties, shrub, shrubs, terrain, fragments;
    short *indices;
    int state, rest[7];
} Light;

typedef struct { short pad[13], lights, tail[2]; } Object;

extern Light D_00262B80[];
extern int *D_002412A0;
extern Object *D_00249064, *D_002490B8[];

extern void TieDetachPointLight_Metropolis(short *, short *, int);
extern void ShrubDetachPointLight_Metropolis(short *, short *, int);
extern void TfragDetachPointLight_Metropolis(short *, short *, int);

void DetachPointLight_Metropolis(int index)
{
    Light *light = &D_00262B80[index];
    register short *start __asm__("$4");

    if (!light->indices)
        return;
    start = light->indices + light->tie;
    TieDetachPointLight_Metropolis(start, start + light->ties, index);

    if (*D_002412A0 > 1) {
        int i, j;
        for (i = 1; i < *D_002412A0; i++) {
            Object *objects = D_002490B8[i];
            short *src = light->indices + light->tie;
            for (j = 0; j < light->ties; j++) {
                int id = *src++;
                objects[id].lights = D_00249064[id].lights;
            }
        }
    }

    light->tie = 0;
    light->ties = 0;
    start = light->indices;
    start += light->shrub;
    ShrubDetachPointLight_Metropolis(start, start + light->shrubs, index);

    light->shrub = 0;
    light->shrubs = 0;
    start = light->indices;
    {
        register int first __asm__("$3") = light->terrain;
        start += first;
    }
    TfragDetachPointLight_Metropolis(start, start + light->fragments, index);
    light->terrain = 0;
    light->fragments = 0;
}
