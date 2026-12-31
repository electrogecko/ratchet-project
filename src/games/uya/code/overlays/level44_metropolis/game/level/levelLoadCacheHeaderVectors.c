typedef struct {float x,y,z,w;} __attribute__((aligned(16))) V;
extern V D_002484A0,D_002484B0,D_002484C0,D_002484D0;
extern V *D_001DCC50;
void levelLoadCacheHeaderVectors_Metropolis(V *p)
{
    D_002484A0 = *p++;
    D_002484B0 = *p++;
    D_002484C0 = *p++;
    D_002484D0 = *p++;
    D_001DCC50 = p;
}
