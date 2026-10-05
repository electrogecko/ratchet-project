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




extern void *g_networkPacketHandlers_Metropolis[16];          
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern void matchStateApplyForwardedScoreEvent_Metropolis(const void *packet);
extern void matchStateReceiveForwardedSummaryPacket_Metropolis(const void *packet);

 






void networkClearPacketHandlers_Metropolis(void)
;

 







int networkReceiveForwarded0cPacket_Metropolis(
    void *dispatch0, void *dispatch1, void *dispatch2, const void *packet)
;

 







int networkReceiveForwarded68Packet_Metropolis(
    void *dispatch0, void *dispatch1, void *dispatch2, const void *packet)
{
    unsigned char local[0x68];
    (void)dispatch0;
    (void)dispatch1;
    (void)dispatch2;
    memCopy_Metropolis(local, packet, 0x68);
    matchStateReceiveForwardedSummaryPacket_Metropolis(local);
    return 0x68;
}
