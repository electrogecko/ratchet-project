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




extern unsigned char g_uiGroupBufferAllocators_Metropolis[];  
extern int g_uiGroupBufferAllocatorsInitialized_Metropolis;    
extern unsigned char uiFixedBlockAllocatorVtable_Metropolis[];         
extern unsigned char uiFixedBlockAllocatorDestroyVtable_Metropolis[];  

extern void func_0x00118ed0(void (*callback)(void));
extern void cppOperatorDeleteNoop_Metropolis(void *object);










 








void uiFixedBlockAllocatorInitBuffer_Metropolis(
    void *allocator,
    unsigned int blockSize,
    void *buffer,
    unsigned int capacityBytes)
;

 






void *uiFixedBlockAllocatorConstruct_Metropolis(void *allocator)
;

 







void uiFixedBlockAllocatorDestroy_Metropolis(void *allocator, int destroyFlags)
;

 









void *uiFixedBlockAllocatorAlloc_Metropolis(void *allocator)
;

 







void *uiFixedBlockAllocatorAllocSized_Metropolis(void *allocator, unsigned int requestedBytes)
{
    if ((*(unsigned int *)((unsigned char *)( allocator ) + 0x0c))  < requestedBytes) {
        return 0;
    }
    return uiFixedBlockAllocatorAlloc_Metropolis(allocator);
}

 







void uiFixedBlockAllocatorDeletingDtor_Metropolis(void *allocator, int destroyFlags)
;

 








void *uiGetEngineGroupBufferAllocator_Metropolis(int groupIndex)
;

 











int uiCreateEngineGroupBuffer_Metropolis(
    void *engine,
    int groupIndex,
    int capacityBytes,
    void *buffer,
    int blockSize)
;
