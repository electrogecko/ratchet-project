// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct CollHeader
{
    unsigned int cellDataOff;
    unsigned short root[1];
};

extern struct CollHeader *D_00248200;

void *collisionCellLookupByGridCoords_Metropolis(int x, int y, int z)
{
    struct CollHeader *hdr = D_00248200;
    char *cellBase = (char *)hdr + hdr->cellDataOff;
    unsigned short *lvl = hdr->root;
    int iz = z - lvl[0];
    int iy;
    int ix;
    if (iz < 0 || iz >= lvl[1])
    {
        return 0;
    }
    if (lvl[iz + 2] == 0)
    {
        return 0;
    }
    lvl = (unsigned short *)((char *)hdr + (lvl[iz + 2] << 2));
    iy = y - lvl[0];
    if (iy < 0 || iy >= lvl[1])
    {
        return 0;
    }
    if (lvl[iy + 2] == 0)
    {
        return 0;
    }
    lvl = (unsigned short *)((char *)hdr + (lvl[iy + 2] << 2));
    ix = x - lvl[0];
    if (ix < 0 || ix >= lvl[1])
    {
        return 0;
    }
    if (lvl[ix + 2] == 0xFFFF)
    {
        return 0;
    }
    return cellBase + (lvl[ix + 2] << 7);
}
