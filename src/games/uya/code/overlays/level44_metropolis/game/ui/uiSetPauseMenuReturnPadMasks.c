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




extern void frameNoopCallback_Metropolis(void);
extern int soundPlayGlobalDefinition_Metropolis(int soundIndex, int flags, void *owner);

extern unsigned char *g_pauseMenuInputContext_Metropolis;  

extern int g_pauseMenuReturnMode_Metropolis;        
extern int g_pauseMenuReturnGateReady_Metropolis;   
extern int g_pauseMenuReturnResult_Metropolis;      
extern int g_pauseMenuReturnPromptArg1_Metropolis;  
extern int g_pauseMenuReturnPromptArg2_Metropolis;  
extern int g_pauseMenuReturnPromptArg3_Metropolis;  
extern unsigned char g_pauseMenuReturnPromptFlags_Metropolis;  
extern unsigned int g_pauseMenuReturnAcceptMask_Metropolis;    
extern unsigned int g_pauseMenuReturnCancelMask_Metropolis;    
extern int g_pauseMenuReturnLeftBound_Metropolis;   
extern int g_pauseMenuReturnRightBound_Metropolis;  
extern unsigned char g_pendingPauseControlsReturn_Metropolis;  



 







void uiClearPauseMenuReturnResult_Metropolis(void)
;

 







int uiGetPauseMenuReturnResult_Metropolis(void)
;

 















void uiSetPauseMenuReturnPadMasks_Metropolis(
    unsigned int acceptMask, unsigned int cancelMask)
{
    g_pauseMenuReturnAcceptMask_Metropolis = 0x40;
    g_pauseMenuReturnCancelMask_Metropolis = 0x10;  
    if (acceptMask != 0xFFFF) {
        g_pauseMenuReturnAcceptMask_Metropolis = acceptMask;
    }
    g_pauseMenuReturnCancelMask_Metropolis = cancelMask;
}

 








void uiSetPauseMenuReturnBounds_Metropolis(int left, int right)
;

 















int uiArmPauseMenuReturnGate_Metropolis(
    int mode, int arg1, int arg2, int arg3, unsigned char flags)
;

 






















int uiPollPauseMenuReturnGate_Metropolis(void)
;

 







void uiResetPauseMenuReturnGate_Metropolis(void)
;

 










unsigned char uiHasPendingPauseControlsReturn_Metropolis(void)
;

 








void uiClearPendingPauseControlsReturn_Metropolis(void)
;
