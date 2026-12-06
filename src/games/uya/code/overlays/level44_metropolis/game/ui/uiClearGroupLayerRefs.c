/* shelf-compile-profile: shared */

struct UiGroupLayerRefs {
    int *refs[35];
};

void uiClearGroupLayerRefs_Metropolis(struct UiGroupLayerRefs *group)
{
    int i = 0;

    do
    {
        group->refs[0][i + 20] = 0;
        i++;
    } while (i < 35);
}
