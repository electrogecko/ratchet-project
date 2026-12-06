/* shelf-compile-profile: shared */

typedef unsigned int u128 __attribute__((mode(TI)));
extern int cameraFindFocusVolumeAtPosition_Metropolis(u128 *, float);

int cameraHasValidFocusProbe_Metropolis(u128 *pos)
{
    u128 tmp = *pos;

    return cameraFindFocusVolumeAtPosition_Metropolis(&tmp, 0.0f) != 0;
}
