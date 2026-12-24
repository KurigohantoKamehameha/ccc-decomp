#include "game/battle.h"
#include "game/battle_hud.h"
#include "game/rng.h"
extern "C" {

struct LocalPad {
    char p0[0x44];
    int pressed7;
    char p48[0xC];
    int pressed9;
    char p58[0xC];
    int pressed11;
};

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

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void AddMp(Battle *b, int i, int d)
{
    b->side[i].mpUsed += d;
}

inline bool Trig(int v)
{
    return v == 0;
}

int Battle_RollFoeCmd(Battle *battle, int side, int *act, int idx)
{
    int r = 0;
    int used = 0;
    int back = 0;
    if (Battle_IsCmdRolling(battle)) {
        if (Battle_StepCmdRollTimer(battle)) {
            int o = side == 0;
            int pick = 0;
            if (!battle->side[o].used[idx]) {
                int c = battle->side[o].cmd[idx];
                if (BattleCmd_IsBreak(c)) {
                    used = 1;
                    *act = 1;
                } else if (BattleCmd_IsAttack(c)) {
                    used = 1;
                    *act = 3;
                } else if (BattleCmd_IsGuard(c)) {
                    used = 1;
                    *act = 2;
                } else if (BattleCmd_IsNone(c)) {
                    used = 1;
                    *act = 2;
                } else
                    pick = 1;
            } else {
                pick = 1;
                used = pick;
            }
            if (pick) {
                Rng g;
                unsigned short k = g.Next() % 3u;
                *act = g_RollCmdActions[k];
            }
            if (idx == 5)
                Battle_SetCmdRolling(battle, 0);
            r = 1;
        }
    } else {
        BattleCmd_ChangeByInput(&battle->side[side].pickedCmd, ((BattleHud *)battle->hud));
        if (Trig(g_Pad.pressed7)) {
            Battle_SetCmdRolling(battle, (void *)1);
            Battle_StartCmdRollTimer(battle, 2);
            back = 1;
        } else if (Trig(g_Pad.pressed9)) {
            switch (battle->side[side].pickedCmd) {
            case 1:
                r = used = 1;
                *act = 1;
                break;
            case 3:
                r = used = 1;
                *act = 3;
                break;
            case 2:
                r = used = 1;
                *act = 2;
                break;
            default:
                if (*act)
                    r = 1;
                break;
            }
        } else if (Trig(g_Pad.pressed11)) {
            {
                int v = (((BattleHud *)battle->hud)->supportFlags & 1) ^ 1;
                BattleHud_OpenSupport(((BattleHud *)battle->hud), v != 0);
            }
            battle->side[side].pickedCmd = 0;
            Pad_Clear(&g_Pad);
            Play(0, true);
        }
    }
    if (r)
        Play(3, true);
    else if (back)
        Play(3, true);
    if (used) {
        int v = Battle_GetCmdMpCost(battle, side, idx);
        AddMp(g_Battle, side, -v);
        if (BattleCmd_IsHougu(battle->side[side].cmd[idx])) {
            if (battle->side[0].houguCount > 0)
                battle->side[0].houguCount--;
        }
    }
    return r;
}
}
