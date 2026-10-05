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




extern int g_modeOverlayReturnMode_Metropolis;                           
extern int g_modeOverlayInternalState_Metropolis;                        
extern int g_modeOverlayCurrentStreamState_Metropolis;                   
extern int g_modeCurrentGameplayMode_Metropolis;                         
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                 
extern unsigned char g_modeOverlayPendingRequest_Metropolis;             
extern int g_modeOverlayQueuedReturnMode_Metropolis;                     
extern int g_modeOverlayDirtyPromptState_Metropolis;                     
extern float g_mode8SharedMeterValue_Metropolis;                         
extern unsigned char g_mode8SlotState_Metropolis[][0x20];                
 

extern int g_mode4PageCarouselDelayTicks_Metropolis[];                   
extern int vaFastDecTimeInt_Metropolis(int *timer);                      
extern void modeOverlayRequestAsyncSavePrompt_Metropolis(
    void *saveCallback, int returnMode, void *completionCallback);

 




void modeOverlaySetReturnMode_Metropolis(int mode)
;

 




unsigned int modeOverlayHasPendingRequest_Metropolis(void)
;

 




float mode8GetSharedMeterValue_Metropolis(void)
;

 




void modeOverlaySetInternalState3_Metropolis(void)
;

 




void modeOverlayFlagDirtyPrompt_Metropolis(void)
;

 




void modeOverlayFlagForceAccept_Metropolis(void)
;

 




void modeOverlayFlagPopStackOnAccept_Metropolis(void)
;

 




void modeOverlayClearAcceptCancelFlags_Metropolis(void)
;

 




void modeOverlayClearPromptFlags_Metropolis(void)
;

 





void mode8ClearSlotState_Metropolis(int slot)
;

 




int mode4PageCarouselTickDelay_Metropolis(void)
;

 





int mode4PageCarouselInterpolateTextX_Metropolis(float start, float end, float t)
;

 




int modeOverlaySetQueuedReturnMode_Metropolis(unsigned int mode)
{
    if (mode >= 4) return 0;
    g_modeOverlayQueuedReturnMode_Metropolis = (int)mode;
    g_modeOverlayPromptFlags_Metropolis |= 0x1000;
    return 1;
}

 




int modeIsCurrentOrPendingLevelStreamFade_Metropolis(void)
;

 




void modeOverlayRequestAsyncLoadPrompt_Metropolis(
    void *loadCallback, int returnMode, void *completionCallback)
;
