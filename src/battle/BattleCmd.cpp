#include "game/addr.h"
#include "game/battle_hud.h"
#include "game/battle_cmd_funcs.h"
#include "game/pad.h"
#include "game/rng.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

int BattleCmd_GetMatchup(int cmd, int matchup)
{
    int result = 0;
    if (cmd == 1) {
        if (matchup == 0)
            result = 3;
        else if (matchup == 1)
            result = 2;
        else if (matchup == 2)
            result = 1;
    } else if (cmd == 2) {
        if (matchup == 0)
            result = 1;
        else if (matchup == 1)
            result = 3;
        else if (matchup == 2)
            result = 2;
    } else if (cmd == 3) {
        if (matchup == 0)
            result = 2;
        else if (matchup == 1)
            result = 1;
        else if (matchup == 2)
            result = 3;
    }
    return result;
}

int BattleCmd_GetSkillSlot(int cmd)
{
    int slot = -1;
    if (cmd >= 21 && cmd < 33)
        slot = cmd - 21;
    return slot;
}

int BattleCmd_IsReadWinOrLose(int cmd)
{
    return cmd == 4 || cmd == 5 || cmd == 6;
}

int BattleCmd_IsReadWin(int cmd)
{
    return cmd == 7 || cmd == 8 || cmd == 9;
}

int BattleCmd_IsRandom(int cmd)
{
    return cmd == 13 || cmd == 14 || cmd == 15;
}

int BattleCmd_IsRandomAfterPrev(int cmd)
{
    return cmd == 16 || cmd == 17 || cmd == 18;
}

int BattleCmd_IsReadEven(int cmd)
{
    return cmd == 10 || cmd == 11 || cmd == 12;
}

int BattleCmd_PickRandom(int any, int skip)
{
    Rng rng;
    int cmd;
    if (any == 0) {
        cmd = rng.Next() % 3 + 1;
    } else {
        int choices[3];
        int i, count, unused;
        for (i = 0; i < 3; i++)
            choices[i] = 0;
        count = 0;
        for (i = 0; i < 3; i++)
            if (i + 1 != skip)
                choices[count++] = i + 1;
        cmd = choices[rng.Next() % count];
    }
    return cmd;
}

static inline int IsPressedState(int state)
{
    int pressed = 0;
    if (state == 0 || state == 1)
        pressed = 1;
    return pressed;
}

unsigned char BattleCmd_IsPressed(int cmd)
{
    unsigned char pressed = 0;
    switch (cmd) {
    case 1:
        pressed = IsPressedState(g_Pad.btn[PAD_LEFT].pressed);
        break;
    case 2:
        pressed = IsPressedState(g_Pad.btn[PAD_UP].pressed);
        break;
    case 3:
        pressed = IsPressedState(g_Pad.btn[PAD_RIGHT].pressed);
        break;
    }
    return pressed;
}

int BattleCmd_ReadInput(int *out, BattleHud *hud)
{
    int done = 0;
    if (BattleCmd_IsPressed(1)) {
        done = 1;
        *out = done;
        hud->blinkOn[1] = 0;
        hud->blinkTimer[1] = 0.0f;
    } else if (BattleCmd_IsPressed(2)) {
        *out = 2;
        hud->blinkOn[1] = 0;
        hud->blinkTimer[1] = 0.0f;
        done = 1;
    } else if (BattleCmd_IsPressed(3)) {
        *out = 3;
        hud->blinkOn[1] = 0;
        hud->blinkTimer[1] = 0.0f;
        done = 1;
    }
    if (done) {
        void *sound = g_Sound;
        int priority = 1;
        Sound_PlaySeIndex((Sound *)sound, 2, priority, 0, 127, 64);
    }
    return done;
}

void BattleCmd_ChangeByInput(int *st, BattleHud *battleHud)
{
    int s = *st;
    if (s == 0)
        BattleCmd_ReadInput(st, battleHud);
    else if (s == 1) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, battleHud);
    } else if (s == 2) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, battleHud);
    } else if (s == 3) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, battleHud);
    }
}

int BattleCmd_GetHitKind(int cmd)
{
    int kind = 0;
    switch (cmd) {
    case BATTLE_CMD_ATTACK:
        kind = 1;
        break;
    case BATTLE_CMD_BREAK:
        kind = 2;
        break;
    case BATTLE_CMD_GUARD:
        kind = 3;
        break;
    }
    return kind;
}

int BattleCmd_IsAttack(Addr cmd)
{
    return cmd == BATTLE_CMD_ATTACK;
}

int BattleCmd_IsBreak(Addr cmd)
{
    return cmd == BATTLE_CMD_BREAK;
}

int BattleCmd_IsGuard(Addr cmd)
{
    return cmd == BATTLE_CMD_GUARD;
}

int BattleCmd_IsSkill(Addr cmd)
{
    return cmd >= 21 && cmd < 34;
}

int BattleCmd_IsHougu(int cmd)
{
    return cmd >= BATTLE_CMD_HOUGU && cmd < 34;
}

int BattleCmd_IsNone(int cmd)
{
    return cmd == BATTLE_CMD_NONE;
}

int BattleCmd_FromSkillSlot(int slot)
{
    return slot + 0x15;
}

int BattleCmd_MatchesFilter(int filter, int cmd)
{
    int matches = 0;
    if (filter == 0 || filter == 5)
        matches = 1;
    else if (filter == 1 && cmd == BATTLE_CMD_BREAK)
        matches = 1;
    else if (filter == 2 && cmd == BATTLE_CMD_ATTACK)
        matches = 1;
    else if (filter == 3 && cmd == BATTLE_CMD_GUARD)
        matches = 1;
    else if (filter == 4 && BattleCmd_IsSkill(cmd))
        matches = 1;
    else if (filter == 6 && BattleCmd_IsSkill(cmd) && !BattleCmd_IsHougu(cmd))
        matches = 1;
    return matches;
}
