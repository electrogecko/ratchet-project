/* shelf-compile-profile: shared */
 

 





































 








typedef struct Moby {
    float bSphere[4];            
    float position[4];           
    char state;                  
    unsigned char group;         
    char mClass;                 
    unsigned char opacity;       
    void *pClass;                
    struct Moby *pChain;         
    float scale;                 
    char updateDist;             
    char drawn;                  
    short drawDist;              
    unsigned short modeBits;     
    unsigned short modeBits2;    
    unsigned int lights;         
    unsigned int primaryColor;   
    char unk_40[0x24];           
    void *pUpdate;               
    void *pVar;                  
    char unk_6c[0x2];            
    char shadow;                 
    char shadowIndex;            
    float shadowPlane;           
    float shadowRange;           
    char unk_78[0x6];            
    short color;                 
    float lSphere[4];            
    void *guberMoby;             
    char unk_94[0x14];           
    char triggers;               
    char standardDeathCalled;    
    short oClass;                
    char unk_ac[0xc];            
    struct Moby *pParent;        
    char unk_bc[0x4];            
    float rMtx[12];              
    float rotation[4];           
} Moby;

 

typedef char uya_assert_Moby_is_0x100[(sizeof(Moby) == 0x100) ? 1 : -1];




extern void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int a, int b);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern void guberMobyDeleteAndMobyDelete_Metropolis(void *moby);
extern int weaponRewardHasQueuedClaimEvent_Metropolis(void *moby);

extern unsigned char vaPlayerObfuscateAddr_Metropolis[];    













static unsigned int decodeA5(const unsigned char *field)
;

 












int weaponRewardGetNetworkStateBlock_Metropolis(unsigned char *moby, void **ptrOut,
                                                int *sizeOut)
{
    void *block = *(void **)(moby + 0x0068 );

    *sizeOut = 0x10;
    *ptrOut = block;
    return 0;
}

 









void *weaponRewardQueueCleanupEvent_Metropolis(void *moby)
;

 









void weaponRewardDeferredDeleteIfDone_Metropolis(unsigned char *moby)
;

 













void weaponRewardQueueClaimEvent_Metropolis(void *moby, int playerUid)
;

 














void weaponRewardQueueMaskEvent_Metropolis(unsigned char *moby)
;

 
































int weaponRewardPlayerCanClaim_Metropolis(unsigned char *p, void *moby,
                                          int requireNoQueuedClaim)
;
