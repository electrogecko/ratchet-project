/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
extern int collisionCellLookupByGridCoords_Metropolis(int, int, int);

int collisionCellLookupAxisNeighbor_Metropolis(int x0, int y0, int z0, int x1, int y1, int z1, float frac)
{
    int res, a, b, c;
    if (frac < 0.5f)
    {
        res = collisionCellLookupByGridCoords_Metropolis(x0, y0, z0);
        if (res != 0)
        {
            return res;
        }
        a = x1;
        b = y1;
        c = z1;
    }
    else
    {
        res = collisionCellLookupByGridCoords_Metropolis(x1, y1, z1);
        if (res != 0)
        {
            return res;
        }
        a = x0;
        b = y0;
        c = z0;
    }
    return collisionCellLookupByGridCoords_Metropolis(a, b, c);
}
