/* shelf-compile-profile: shared */

int matchHudMapActorOClassToPseudoPlayerId_Metropolis(int oclass)
{
    switch (oclass)
    {
        case 4255:
            return -10;
        case 4250:
            return -9;
        case 4253:
            return -8;
        case 6683:
            return -7;
        default:
            return -1;
    }
}
