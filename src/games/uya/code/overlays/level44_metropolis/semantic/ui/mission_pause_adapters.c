/* Mission-definition overlay fade and pause-control exit mapping (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_currentHudCanvas_Metropolis; /* 0x241298 */
extern signed char g_uiMissionOverlayAlpha_Metropolis[]; /* 0x246008 */
extern int g_pauseControlOriginalChoice_Metropolis[4]; /* 0x248f00 */
extern int g_pauseControlCurrentChoice_Metropolis[4];  /* 0x248f10 */
extern int g_missionControlChoice_Metropolis[];        /* 0x241278 */
extern void *vaGetMissionDef_Metropolis(void *);
extern void vaDrawScreenOverlay_Metropolis(int,int,int,int);
extern int uiGetActiveGroupIndex_Metropolis(void);

/* uiUpdateAndDrawMissionDefOverlayFade_Metropolis 38 instructions
 * proposed: uiUpdateAndDrawMissionDefOverlayFade == TSV_symbol 0x4e0d68
 * contract: mission flag +0x2518 fades current player's signed alpha by -2 or unsigned-clamped +2 toward 0/0x60, then draws black overlay when nonzero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks: fade-out value 1 becomes -1 rather than clamping; fade-in 0x5f becomes 0x61; player index and mission pointer unchecked
 */
void uiUpdateAndDrawMissionDefOverlayFade_Metropolis(void)
{
    unsigned char *mission=(unsigned char *)vaGetMissionDef_Metropolis(g_currentHudCanvas_Metropolis);
    unsigned int player=mission[0x24c9];
    signed char *alpha=&g_uiMissionOverlayAlpha_Metropolis[player];
    if(mission[0x2518]==0) {
        if(*alpha==0) return;
        *alpha=(signed char)(*alpha-2);
    } else if((unsigned char)*alpha<0x60) {
        *alpha=(signed char)((unsigned char)*alpha+2);
    }
    if(*alpha!=0) vaDrawScreenOverlay_Metropolis(0,0,0,*alpha);
}

/* uiExitPauseControlsMissionDef_Metropolis 40 instructions
 * proposed: uiExitPauseControlsMissionDef == TSV_symbol 0x4af4d0
 * contract: if active player's choice changed, map exact values 1/2 to 1/2 and every other value to zero in mission-indexed output
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks: active player/mission index unchecked; unchanged choice performs no write
 */
void uiExitPauseControlsMissionDef_Metropolis(void)
{
    int player=uiGetActiveGroupIndex_Metropolis();
    unsigned char *mission=(unsigned char *)vaGetMissionDef_Metropolis((void *)player);
    int choice=g_pauseControlCurrentChoice_Metropolis[player];
    int mapped;
    if(choice==g_pauseControlOriginalChoice_Metropolis[player]) return;
    mapped=(choice==1)?1:((choice==2)?2:0);
    g_missionControlChoice_Metropolis[*(int *)(mission+0x2544)]=mapped;
}
