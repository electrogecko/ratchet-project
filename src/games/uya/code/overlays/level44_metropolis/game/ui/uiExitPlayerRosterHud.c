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




extern unsigned char g_uiPlayerPercentHudActiveByGroup_Metropolis[];  
extern unsigned char g_uiTeamStatusHudActive_Metropolis;              
extern unsigned char g_uiPlayerStatusHudActiveByGroup_Metropolis[];   
extern unsigned char g_uiRadarHudActive_Metropolis;                   
extern unsigned char g_uiRadarInsetHudActive_Metropolis;              
extern unsigned char g_uiPlayerRosterHudActive_Metropolis;            
extern unsigned char g_uiPlayerScoreHudActiveByGroup_Metropolis[];    
extern unsigned char g_uiMatchTimerHudActive_Metropolis;              

extern int uiGetActiveGroupIndex_Metropolis(void);
extern int vaClearLayerInActiveGroup_Metropolis(int layerIndex);

 







void uiExitPlayerPercentHud_Metropolis(void)
;

 






void uiExitTeamStatusHud_Metropolis(void)
;

 







void uiExitPlayerStatusHud_Metropolis(void)
;

 






void uiExitRadarHud_Metropolis(void)
;

 






void uiExitRadarInsetHud_Metropolis(void)
;

 






void uiExitPlayerRosterHud_Metropolis(void)
{
    g_uiPlayerRosterHudActive_Metropolis = 0;
    (void)vaClearLayerInActiveGroup_Metropolis(24);
}

 







void uiExitPlayerScoreStatusHud_Metropolis(void)
;

 






void uiExitMatchTimerHud_Metropolis(void)
;
