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




extern int uiWidgetHasPackedFlag_Metropolis(void *widget, int mask);
extern int uiRefCountedIsBaseType_Metropolis(void *object, int typeTag);
extern void uiFlushGifPaging_Metropolis(void);
extern void uiBeginGifPaging_Metropolis(void);
extern void uiRefCountedConstruct_Metropolis(void *);
extern unsigned char g_uiBaseWidgetVtable_Metropolis[];  
void uiWidgetSetPackedFlag_Metropolis(void *,unsigned int,int);
void uiWidgetSetAlignmentBits_Metropolis(void *,unsigned int,unsigned int);




typedef int (*UiWidgetMeasureFn)(void *widget, void *rect);
typedef void (*UiWidgetUpdateFn)(void *widget, void *context);
typedef void (*UiWidgetDrawFn)(void *widget, void *drawContext);

 








void *uiInitBaseWidget_Metropolis(void *widget)
;

 






void uiWidgetSetPackedFlag_Metropolis(void *widget, unsigned int mask, int enabled)
;

 








void uiWidgetSetAlignmentBits_Metropolis(
    void *widget,
    unsigned int horizontal,
    unsigned int vertical)
;

 






void uiWidgetGetAlignmentBits_Metropolis(
    void *widget,
    int *outHorizontal,
    int *outVertical)
{
    *outHorizontal = (int)(((*(unsigned int *)((unsigned char *)( widget ) + 0x0c))  >> 9) & 3);
    *outVertical = (int)(((*(unsigned int *)((unsigned char *)( widget ) + 0x0c))  >> 11) & 3);
}

 






void uiWidgetGetBasePosition_Metropolis(void *widget, float *outX, float *outY)
;

 







int uiWidgetIsBaseTypeOrDefault_Metropolis(void *widget, int typeTag)
;

 






int uiWidgetDispatchMeasure_Metropolis(void *widget, void *rect)
;

 






void uiWidgetDispatchUpdate_Metropolis(void *widget, void *context)
;

 







void uiWidgetDispatchDraw_Metropolis(void *widget, void *drawContext)
;
