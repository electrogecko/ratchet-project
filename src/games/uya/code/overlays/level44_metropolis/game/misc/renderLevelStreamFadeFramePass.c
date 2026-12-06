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




extern int g_renderFramePassFlags_Metropolis;                               
extern int g_renderConditionalValue_Metropolis;                             
extern int g_renderConditionalSource_Metropolis;                            
extern void renderFrameViewPass_Metropolis(int view);                       
extern void renderQueueBlendStatePreset_Metropolis(int preset);            
extern int modeOverlayCanRenderFullFrame_Metropolis(void);                  
extern void modeOverlayRenderStatusPrompt_Metropolis(void);                 
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);     

 





void renderFullGameplayFramePass_Metropolis(void)
;

 





void renderMinimalGameplayFramePass_Metropolis(void)
;

 





void renderLevelStreamFadeFramePass_Metropolis(void)
{
    renderQueueBlendStatePreset_Metropolis(0);
    g_renderFramePassFlags_Metropolis = 0x7F;
    renderFrameViewPass_Metropolis(0);
}

 











void renderConditionalFullFramePass_Metropolis(void)
;

 





void renderOverlayFreezeFramePass_Metropolis(void)
;
