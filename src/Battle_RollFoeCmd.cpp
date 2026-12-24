#include "game/battle.h"
#include "game/battle_hud.h"
extern "C" {
int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };



struct LocalPad { char p0[0x44]; int f44; char p48[0xC]; int f54; char p58[0xC]; int f64; };
extern LocalPad g_Pad;
extern void *g_Sound;
extern int g_RollCmdActions[1];
int Battle_IsCmdRolling(Battle *);
int Battle_StepCmdRollTimer(Battle *);
int BattleCmd_IsBreak(int);
int BattleCmd_IsAttack(int);
int BattleCmd_IsGuard(int);
int BattleCmd_IsNone(int);
int BattleCmd_IsHougu(int);
void Battle_SetCmdRolling(Battle *, void *);
void Battle_StartCmdRollTimer(Battle *, int);
void BattleCmd_ChangeByInput(int *, BattleHud *);
void BattleHud_OpenSupport(BattleHud *, int);
void Pad_Clear(LocalPad *);
int Battle_GetCmdMpCost(Battle *, int, int);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
inline void AddMp(Battle *b, int i, int d) { b->side[i].f50 += d; }
inline bool Trig(int v) { return v == 0; }
int Battle_RollFoeCmd(Battle *b, int side, int *act, int idx)
{
    int r = 0;
    int used = 0;
    int back = 0;
    if (Battle_IsCmdRolling(b)) {
        if (Battle_StepCmdRollTimer(b)) {
            int o = side == 0;
            int pick = 0;
            if (!b->side[o].used[idx]) {
                int c = b->side[o].cmd[idx];
                if (BattleCmd_IsBreak(c)) { used = 1; *act = 1; }
                else if (BattleCmd_IsAttack(c)) { used = 1; *act = 3; }
                else if (BattleCmd_IsGuard(c)) { used = 1; *act = 2; }
                else if (BattleCmd_IsNone(c)) { used = 1; *act = 2; }
                else pick = 1;
            } else { pick = 1; used = pick; }
            if (pick) { Rng g; unsigned short k = g.next() % 3u; *act = g_RollCmdActions[k]; }
            if (idx == 5) Battle_SetCmdRolling(b, 0);
            r = 1;
        }
    } else {
        BattleCmd_ChangeByInput(&b->side[side].f48, ((BattleHud *)b->hud));
        if (Trig(g_Pad.f44)) {
            Battle_SetCmdRolling(b, (void *)1);
            Battle_StartCmdRollTimer(b, 2);
            back = 1;
        } else if (Trig(g_Pad.f54)) {
            switch (b->side[side].f48) {
            case 1: r = used = 1; *act = 1; break;
            case 3: r = used = 1; *act = 3; break;
            case 2: r = used = 1; *act = 2; break;
            default: if (*act) r = 1; break;
            }
        } else if (Trig(g_Pad.f64)) {
            { int v = (((BattleHud *)b->hud)->f7EC & 1) ^ 1; BattleHud_OpenSupport(((BattleHud *)b->hud), v != 0); }
            b->side[side].f48 = 0;
            Pad_Clear(&g_Pad);
            Play(0, true);
        }
    }
    if (r) Play(3, true);
    else if (back) Play(3, true);
    if (used) {
        int v = Battle_GetCmdMpCost(b, side, idx);
        AddMp(g_Battle, side, -v);
        if (BattleCmd_IsHougu(b->side[side].cmd[idx])) {
            if (b->side[0].fB8 > 0) b->side[0].fB8--;
        }
    }
    return r;
}
}
