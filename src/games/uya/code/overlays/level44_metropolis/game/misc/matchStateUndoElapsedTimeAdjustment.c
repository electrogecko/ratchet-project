/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct MatchState {
    char pad0[0x88];
    f32 unk88[13];
    u8 unkBC;
    u8 unkBD;
};
struct CurState {
    char pad0[0x180];
    s32 unk180;
};
struct BigF {
    f32 f;
    s32 a;
    s32 b;
};

s32 func_197640(s32);
void func_1962F8(void);
extern struct MatchState D_1A5E50;
extern struct CurState *D_001D5F30;
extern struct BigF D_001A6BC8;

void matchStateUndoElapsedTimeAdjustment_Metropolis(void) {
    if (D_1A5E50.unkBD != 0 && D_1A5E50.unkBC != 0) {
        s32 idx = func_197640(D_001D5F30->unk180);
        D_1A5E50.unkBC = 0;
        D_1A5E50.unk88[idx] += D_001A6BC8.f;
        func_1962F8();
    }
}
