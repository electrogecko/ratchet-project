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




extern int fontGetCurrentMaxGlyphSize_Metropolis(
    float *outWidth, float *outHeight, int useFallbackGlyph);

extern float g_uiMetricUnitX_Metropolis;               
extern float g_uiMetricUnitY_Metropolis;               
extern float g_uiNormalizedOffsetX_Metropolis;         
extern float g_uiNormalizedOffsetY_Metropolis;         
extern float g_uiScreenWidth_Metropolis;               
extern float g_uiScreenHeight_Metropolis;              
extern float g_uiReferenceWidth_Metropolis;            
extern float g_uiReferenceHeight_Metropolis;           
extern float g_uiNormalizedScreenScale_Metropolis[2];  
extern float g_uiGlyphWidthOverScreenHeight_Metropolis;  
extern float g_uiGlyphLineOverScreenHeight_Metropolis;   
extern int g_uiCurrentWidgetAllocationSize_Metropolis;   

 














void uiRefreshNormalizedScreenScale_Metropolis(void)
;

 







void uiGetNormalizedScreenScale_Metropolis(float *outXScale, float *outYScale)
;

 






















void uiInitDefaultScreenMetrics_Metropolis(int heightMode)
;

 








void uiSetScreenMetrics_Metropolis(float width, float height)
{
    g_uiScreenWidth_Metropolis = width;
    g_uiScreenHeight_Metropolis = height;
    uiRefreshNormalizedScreenScale_Metropolis();
}

 














void uiSetCurrentWidgetAllocationSize_Metropolis(int byteSize)
;

 







int uiGetCurrentWidgetAllocationSize_Metropolis(void)
;
