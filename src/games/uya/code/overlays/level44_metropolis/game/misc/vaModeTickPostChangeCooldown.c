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




extern void *guberEventCreateForMoby_Metropolis(void *moby, int kind, int a, int priority);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src, int bytes);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);

extern int g_modeCooldown;         
extern int g_modeChangeDelay;      
extern int g_modeStackDepth;       
extern int g_modeStack[];          
extern int g_pendingMode;          
extern int g_modeChangeArgA;       
extern int g_modeChangeArgB;       
extern int g_modeChangeFlag;       
extern unsigned int g_collHotspot; 








 








void vaModeSetPostChangeCooldown_Metropolis(int frames)
;

 





void vaModeSetPendingChangeDelay_Metropolis(int frames)
;

 








void vaModeTickPostChangeCooldown_Metropolis(void)
{
    g_modeCooldown--;
    if (g_modeCooldown < 0) {
        g_modeCooldown = 0;
    }
}

 









int vaModePeekStackedMode_Metropolis(void)
;

 

















int vaModePopStackedChange_Metropolis(int argA, int argB)
;

 









void vaFlagQueueDropPositionEvent_Metropolis(unsigned char *moby)
;

 








void vaFlagQueuePickupEvent_Metropolis(void *moby, int playerIndex)
;

 
















void vaFlagQueueReturnEvent_Metropolis(void *moby, unsigned char mode, unsigned char who)
;

 

















int vaFlagIsAtBase_Metropolis(unsigned char *moby)
;

 














unsigned int vaCollHotspot_Metropolis(void)
;

 





















int vaCollExtraMobysSphereFix_Metropolis(float radius, const float *center, void *outCursor)
;
