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




extern unsigned char vaEngine_Metropolis[];  
extern unsigned char uiRefCountedVtable_Metropolis[];        
extern unsigned char uiFrameContainerVtable_Metropolis[];    
extern unsigned char uiTextAreaVtable_Metropolis[];          

extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineGroupHandle_Metropolis(void *engine, int groupIndex);
extern void uiFrameContainerReleaseChildren_Metropolis(void *widget);
extern void cppOperatorDeleteNoop_Metropolis(void *object);






typedef void (*UiGroupFreeFn)(void *group, void *allocation);

static void uiFreeWidgetPrivateAllocation(void *widget)
;

 







void *uiRefCountedConstruct_Metropolis(void *object)
;

 







int uiReleaseRefCountedObject_Metropolis(void *object)
{
    if ((*(int *)((unsigned char *)( object ) + 0x00))  != 0) {
        (*(int *)((unsigned char *)( object ) + 0x00)) --;
    }
    return (*(int *)((unsigned char *)( object ) + 0x00)) ;
}

 






void uiRefCountedDestroyBaseOrFree_Metropolis(void *object, int destroyFlags)
;

 







void uiWidgetDestroyBaseOrFree_Metropolis(void *widget, int destroyFlags)
;

 















void uiDestroyFrameContainerWidget_Metropolis(void *widget, int destroyFlags)
;

 






void uiDestroyFrameWidget_Metropolis(void *widget, int destroyFlags)
;

 






void uiDestroyTextWidget_Metropolis(void *widget, int destroyFlags)
;

 








void uiDestroyTextAreaWidget_Metropolis(void *widget, int destroyFlags)
;

 






void uiDestroyAnimWidget_Metropolis(void *widget, int destroyFlags)
;
