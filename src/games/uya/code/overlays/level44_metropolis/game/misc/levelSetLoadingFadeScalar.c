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




extern int g_levelPreviousSceneId_Metropolis;                            
extern int g_levelLoadedSceneId_Metropolis;                              
extern float g_levelLoadingFadeScalar_Metropolis;                        
extern int g_levelSceneLoadGate_Metropolis;                              
extern int g_levelSceneLoadProgress_Metropolis;                          
extern int g_levelLoadingFixedTimer_Metropolis;                          
extern short g_levelSceneLoadFrame_Metropolis;                           
extern int g_renderLoadingPassSentinel_Metropolis;                       
extern void (*g_levelLoadingFrameCallback_Metropolis)(void);             

extern void renderRefreshCameraBasisVectors_Metropolis(void);
extern void renderEmitBaseVu1GsState_Metropolis(void);
extern void renderQueueLoadingFadeStatePacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern int vaFastDecTimeInt_Metropolis(int *timer);
void levelDrawLoadingFadeOverlay_Metropolis(void);
void levelUpdateLoadingFadeScalar_Metropolis(
    int frame, int duration, int fadeInFrames, int fadeOutFrames);

 




int levelGetPreviousSceneId_Metropolis(void)
;

 




int levelGetLoadedSceneId_Metropolis(void)
;

 




int levelSceneLoadHasAdvanced_Metropolis(void)
;

 




void levelSetLoadingFadeScalar_Metropolis(float fade)
{
    g_levelLoadingFadeScalar_Metropolis = fade;
}

 





void levelUpdateLoadingFadeScalar_Metropolis(
    int frame, int duration, int fadeInFrames, int fadeOutFrames)
;

 




int levelUpdateFixedLoadingFade_Metropolis(void)
;

 







void levelDrawLoadingFadeOverlay_Metropolis(void)
;

 




void levelRenderLoadingFrameTail_Metropolis(void)
;
