/* shelf-compile-profile: g0 */
 
 





































 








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




extern int g_family2LocalOwnerHost_Metropolis;                                






 










int family2MobyGetLocalStateLatch_Metropolis(unsigned char *moby)
;

 








int family2MobySetLocalStateLatch_Metropolis(
    unsigned char *moby, int sequence)
;

 








int family2MobyClearLocalStateLatch_Metropolis(
    unsigned char *moby, int ownerHost, int sequence)
;

 





int family2ObjectIsLocalOwner_Metropolis(const unsigned char *object)
{
    return *(const int *)(object + 4) == g_family2LocalOwnerHost_Metropolis;
}
