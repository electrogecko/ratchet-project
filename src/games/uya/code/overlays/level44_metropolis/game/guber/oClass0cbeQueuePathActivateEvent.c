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




extern void *guberEventCreateForMoby_Metropolis(
    void *moby, int kind, int argument, int priority);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int size);

static void queueWordEvent(void *moby, int value)
;

 







void ammoPickupQueuePickupEvent_Metropolis(void *moby, int playerHandle)
;

 






void *ammoPickupQueueResetEvent_Metropolis(void *moby)
;

 






void *oClass0cbeQueueArmEvent_Metropolis(void *moby)
;

 






void *oClass0cbeQueuePathActivateEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);
}

 







void nodeOrTurretQueueTargetEvent_Metropolis(void *moby, int targetHandle)
;

 







void gatlingTurretQueueTargetEvent_Metropolis(void *moby, int targetHandle)
;

 






void *networkIntegrityQueueFailureEvent_Metropolis(void *moby)
;
