extern int D_002405B0;
extern int D_002405B4;
extern void renderCommitGsDisplayRect_Metropolis(void);

void renderAdjustGsDisplayOffset_Metropolis(int dx, int dy, int clamp)
{
    int x = D_002405B0 + dx;
    int y = D_002405B4 + dy;
    D_002405B0 = x;
    D_002405B4 = y;
    if (clamp)
    {
        int cx = (x >= 0) ? x : 0;
        int cy = (y >= 0) ? y : 0;
        D_002405B0 = (cx <= 3000) ? cx : 3000;
        D_002405B4 = (cy <= 450) ? cy : 450;
    }
    renderCommitGsDisplayRect_Metropolis();
}
