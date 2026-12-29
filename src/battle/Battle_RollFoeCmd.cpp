#include "game/battle.h"
#include "game/battle_hud.h"
#include "game/rng.h"
#include "game/sound_funcs.h"
#include "game/pad_funcs.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_funcs.h"
#include "game/sound_globals.h"
#include "game/pad.h"
extern "C" {
struct LocalPad {
    char p0[0x44];
    int pressed7;
    char p48[0xC];
    int pressed9;
    char p58[0xC];
    int pressed11;
};

extern int g_RollCmdActions[1];
void BattleHud_OpenSupport(BattleHud *, int);

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void AddMp(Battle *battle, int i, int d)
{
    battle->side[i].mpUsed += d;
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
        if (Trig(((LocalPad *)&g_Pad)->pressed7)) {
            Battle_SetCmdRolling(battle, (unsigned char)((void *)1));
            Battle_StartCmdRollTimer(battle, 2);
            back = 1;
        } else if (Trig(((LocalPad *)&g_Pad)->pressed9)) {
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
        } else if (Trig(((LocalPad *)&g_Pad)->pressed11)) {
            {
                int v = (((BattleHud *)battle->hud)->supportFlags & 1) ^ 1;
                BattleHud_OpenSupport(((BattleHud *)battle->hud), v != 0);
            }
            battle->side[side].pickedCmd = 0;
            Pad_Clear((PadRepeat *)((LocalPad *)&g_Pad));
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
