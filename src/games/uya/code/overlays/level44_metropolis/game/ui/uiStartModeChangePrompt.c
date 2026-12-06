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




extern int g_uiModeChangePromptAction_Metropolis;  
extern int g_uiModeChangePromptPhase_Metropolis;   
extern int g_uiModeChangeSaveTimer_Metropolis;     
extern int g_uiModeChangeConfirmTimer_Metropolis;  
extern unsigned char g_uiModeChangeDirty_Metropolis;  
extern void (*g_uiModeChangeStackedCallback_Metropolis)(void);  
extern int g_currentModeId_Metropolis;  
extern unsigned char g_uiConfirmAcceptCallback_Metropolis[];  
extern unsigned char g_uiConfirmFinishCallback_Metropolis[];  
extern unsigned char g_uiTimedConfirmFinishCallback_Metropolis[];  
extern void saveBufferStartDirtyWriteIfNeeded_Metropolis(void);
extern void modeOverlayFlagDirtyPrompt_Metropolis(void);
extern void modeOverlayRequestAsyncSavePrompt_Metropolis(void *,int,void *);
extern void modeOverlayRequestAsyncLoadPrompt_Metropolis(void *,int,void *);
extern void modeOverlayRequestAsyncConfirmPrompt_Metropolis(void *,int,void *);
extern void vaModeRequestChange_Metropolis(int,int,int,int);
extern int vaModePopStackedChange_Metropolis(int,int);
extern void uiDrawModeChangePromptText_Metropolis(void);
extern int uiApplyModeChangePromptDecision_Metropolis(void);
extern void func_0x001950f8(int);

 


















void uiStartModeChangePrompt_Metropolis(int actionId)
{
    g_uiModeChangePromptAction_Metropolis = actionId;
    g_uiModeChangePromptPhase_Metropolis = 0;
}

 














void uiClearModeChangePrompt_Metropolis(void)
;

 





void uiRunModeChangeSaveCallback_Metropolis(void)
;

 





int uiStepPopStackedModePrompt_Metropolis(void)
;

 





void uiStepMarkDirtyModeChangePrompt_Metropolis(void)
;

 





void uiStepAsyncSaveModeChangePrompt_Metropolis(void)
;

 





void uiStepAsyncLoadModeChangePrompt_Metropolis(void)
;

 





void uiStepTimedAsyncSavePrompt_Metropolis(void)
;

 





void uiStepAsyncConfirmModeChangePrompt_Metropolis(void)
;

 





void uiStepTimedAsyncConfirmPrompt_Metropolis(void)
;

 





void uiStepImmediateModeChangePrompt_Metropolis(void)
;

 





void uiDispatchModeChangePrompt_Metropolis(void)
;
