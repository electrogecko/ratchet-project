/* Player-status alert/ammo and score pulse helpers (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_playerStatusAlertActive_Metropolis[4]; /* 0x2437d0 */
extern float g_playerStatusAlertRatio_Metropolis[4];          /* 0x2437d8 */
extern int g_playerStatusAlertColor_Metropolis[4];            /* 0x2437e8 */
extern unsigned char g_playerStatusAmmoCacheEnabled_Metropolis[4]; /* 0x2437a8 */
extern int g_playerStatusCurrentAmmo_Metropolis[4];            /* 0x2437b0 */
extern int g_playerStatusMaxAmmo_Metropolis[4];                /* 0x2437c0 */
extern char g_playerStatusAmmoText_Metropolis[4][0x18];        /* 0x2b1f40 */
extern const char g_uiEmptyString_Metropolis[];                /* 0x243878 */
extern const char g_uiAmmoFormat_Metropolis[];                 /* 0x243880 */
extern int g_scoreBarPulseTicks_Metropolis[];                  /* 0x248c00 */
extern float g_scoreBarPulsePhase_Metropolis[];                /* 0x248c08 */
extern unsigned long long g_scoreBarPulseColor_Metropolis[];   /* 0x248c10 */
extern float g_scoreBarPulseStep_Metropolis;                   /* 0x243aac */
extern int func_0x00120048(char *,const char *,...);
extern unsigned long long vaColorLerpFunc_Metropolis(float,unsigned long long,unsigned int);

/* uiSetPlayerStatusAlertMeter_Metropolis 26 instructions
 * proposed: uiSetPlayerStatusAlertMeter == TSV_symbol 0x49f790
 * contract: activate player alert, store clamp(1-ratio,0,1), and publish color
 * confidence: high; risks: player index unchecked and NaN bypasses both comparisons
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiSetPlayerStatusAlertMeter_Metropolis(int color,int player,float ratio)
{ float value=1.0f-ratio; g_playerStatusAlertActive_Metropolis[player]=1; g_playerStatusAlertRatio_Metropolis[player]=value; if(value>1.0f)g_playerStatusAlertRatio_Metropolis[player]=1.0f; if(g_playerStatusAlertRatio_Metropolis[player]<0.0f)g_playerStatusAlertRatio_Metropolis[player]=0.0f; g_playerStatusAlertColor_Metropolis[player]=color; }

/* uiFormatPlayerStatusAmmoText_Metropolis 48 instructions
 * proposed: uiFormatPlayerStatusAmmoText == TSV_symbol 0x49f4a8
 * contract: consume/clear alert override, optionally cache ammo pair, then format empty for 0/0 or retail ammo template with current value
 * confidence: high; risks: fixed 0x18-byte buffer relies on formatter/template bounds; player unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiFormatPlayerStatusAmmoText_Metropolis(int current,int maximum,int player)
{
    if(g_playerStatusAlertActive_Metropolis[player]) g_playerStatusAlertRatio_Metropolis[player]=0.0f;
    g_playerStatusAlertActive_Metropolis[player]=0;
    if(g_playerStatusAmmoCacheEnabled_Metropolis[player]) { g_playerStatusCurrentAmmo_Metropolis[player]=current; g_playerStatusMaxAmmo_Metropolis[player]=maximum; }
    if(current==0 && maximum==0) func_0x00120048(g_playerStatusAmmoText_Metropolis[player],g_uiEmptyString_Metropolis);
    else func_0x00120048(g_playerStatusAmmoText_Metropolis[player],g_uiAmmoFormat_Metropolis,current);
}

/* uiUpdateScoreBarPulseColor_Metropolis 49 instructions
 * proposed: uiUpdateScoreBarPulseColor == TSV_symbol 0x4a5530
 * contract: inactive pulse stores base color; active pulse advances phase, wraps values above 1 to zero, lerps from 0x80ffffff, and decrements ticks
 * confidence: high; risks: negative/NaN phases are not clamped and array index unchecked
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void uiUpdateScoreBarPulseColor_Metropolis(int bar,int baseColor)
{
    if(g_scoreBarPulseTicks_Metropolis[bar]==0) { g_scoreBarPulseColor_Metropolis[bar]=(unsigned int)baseColor; return; }
    g_scoreBarPulsePhase_Metropolis[bar]+=g_scoreBarPulseStep_Metropolis;
    if(g_scoreBarPulsePhase_Metropolis[bar]>1.0f) g_scoreBarPulsePhase_Metropolis[bar]=0.0f;
    g_scoreBarPulseColor_Metropolis[bar]=vaColorLerpFunc_Metropolis(g_scoreBarPulsePhase_Metropolis[bar],0xffffffff80ffffffULL,(unsigned int)baseColor);
    --g_scoreBarPulseTicks_Metropolis[bar];
}
