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
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern int weaponPickupHasFixedWeaponId_Metropolis(void *moby);
extern int weaponPickupIsOClass1b0b_Metropolis(void *moby);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(void *moby);
extern int weaponPickupIsOClass1af2_Metropolis(void *moby);
extern void weaponPickupEnsureLinkedHeldVisual_Metropolis(void *moby);
extern void weaponPickup1af3CleanupOrDelete_Metropolis(void *moby);
extern int weaponPickupIsEnabledForGameMode_Metropolis(unsigned char *moby);



















 








void weaponPickupFunctionSlot08Noop_Metropolis(Moby *moby)
;

 









int weaponPickupGetNetworkStateBlockNoop_Metropolis(void *moby, int *ptrOut, int *sizeOut)
;

 








void *weaponPickupQueueCleanupEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);
}

 









void weaponPickupQueuePlayerTakeEvent_Metropolis(void *moby, int playerUid)
;

 





















void weaponPickupDeleteLinkedHeldMoby_Metropolis(void *moby)
;

 

























void weaponPickupDeleteOrDeactivateMoby_Metropolis(void *moby, void *unused0,
                                                   void *unused1)
;

 




























void weaponPickupArmDelayedRespawn_Metropolis(void *moby, void *unused0, void *unused1)
;
