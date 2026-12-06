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




 







extern unsigned char guiBehaviorHeaderVtable_Metropolis[];  
extern unsigned char guiAnimBehaviorVtable_Metropolis[];    

 


























void *guiBehaviorHeaderInit_Metropolis(void *header)
;

 































void guiBehaviorSetPositionVector_Metropolis(void *behaviour, float x, float y,
                                             float z, float w)
;

 



























void guiBehaviorSetVisibleFloat_Metropolis(void *behaviour, int visible)
;

 



















void guiBehaviorSetScaleVector_Metropolis(void *behaviour, float x, float y,
                                          float z, float w)
{
    *(float *)(*(char **)((char *)behaviour + 0x04 ) + 0) = x;
    *(float *)(*(char **)((char *)behaviour + 0x04 ) + 4) = y;
    *(float *)(*(char **)((char *)behaviour + 0x04 ) + 8) = z;
    *(float *)(*(char **)((char *)behaviour + 0x04 ) + 12) = w;
}

 
















void *guiAnimBehaviorBaseCtor_Metropolis(void *object)
;

 






































void guiProgressBarBehaviorSetStartVector_Metropolis(void *behaviour,
                                                     unsigned int colorA,
                                                     unsigned int colorB)
;

 











void guiProgressBarBehaviorSetEndVector_Metropolis(void *behaviour,
                                                   unsigned int colorA,
                                                   unsigned int colorB)
;

 































