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




extern unsigned char g_family2ActiveActorTargetTable_Metropolis[];           
extern int g_family2ActorTargetSearchInitialized_Metropolis;                 
extern int g_family2ActorTargetSearchTable_Metropolis[];                     





 










int family2ObjectUnregisterActiveActorTarget_Metropolis(int uid)
{
    int i;
    for (i = 0; i < 40 ; ++i) {
        int *record = (int *)(g_family2ActiveActorTargetTable_Metropolis + i * 0x0C);
        if (record[0] == uid) {
            record[0] = 0;
            return 1;
        }
    }
    return -1;
}

 








void family2ActorTargetEnsureSearchTableInit_Metropolis(void)
;
