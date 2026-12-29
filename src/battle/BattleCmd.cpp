#include "game/battle_cmd_funcs.h"
#include "game/pad.h"
#include "game/rng.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

int BattleCmd_GetMatchup(int a, int b)
{
    int r = 0;
    if (a == 1) {
        if (b == 0)
            r = 3;
        else if (b == 1)
            r = 2;
        else if (b == 2)
            r = 1;
    } else if (a == 2) {
        if (b == 0)
            r = 1;
        else if (b == 1)
            r = 3;
        else if (b == 2)
            r = 2;
    } else if (a == 3) {
        if (b == 0)
            r = 2;
        else if (b == 1)
            r = 1;
        else if (b == 2)
            r = 3;
    }
    return r;
}

int BattleCmd_GetSkillSlot(int p0)
{
    int ret = -1;
    if (!((p0 < 21) != 0)) {
        if (!((p0 < 33) == 0)) {
            ret = (p0 - 21);
        }
    }
    return ret;
}

int BattleCmd_IsReadWinOrLose(int p0)
{
    return ((((unsigned int)(p0 ^ 4) < 1) | ((unsigned int)(p0 ^ 5) < 1)) | ((unsigned int)(p0 ^ 6) < 1));
}

int BattleCmd_IsReadWin(int p0)
{
    return ((((unsigned int)(p0 ^ 7) < 1) | ((unsigned int)(p0 ^ 8) < 1)) | ((unsigned int)(p0 ^ 9) < 1));
}

int BattleCmd_IsRandom(int p0)
{
    return ((((unsigned int)(p0 ^ 0xD) < 1) | ((unsigned int)(p0 ^ 0xE) < 1)) | ((unsigned int)(p0 ^ 0xF) < 1));
}

int BattleCmd_IsRandomAfterPrev(int p0)
{
    return ((((unsigned int)(p0 ^ 0x10) < 1) | ((unsigned int)(p0 ^ 0x11) < 1)) | ((unsigned int)(p0 ^ 0x12) < 1));
}

int BattleCmd_IsReadEven(int p0)
{
    return ((((unsigned int)(p0 ^ 0xA) < 1) | ((unsigned int)(p0 ^ 0xB) < 1)) | ((unsigned int)(p0 ^ 0xC) < 1));
}

int BattleCmd_PickRandom(int any, int skip)
{
    Rng r;
    int ret;
    if (any == 0) {
        ret = r.Next() % 3 + 1;
    } else {
        int c[3];
        int i, n, v;
        for (i = 0; i < 3; i++)
            c[i] = 0;
        n = 0;
        for (i = 0; i < 3; i++)
            if (i + 1 != skip)
                c[n++] = i + 1;
        ret = c[r.Next() % n];
    }
    return ret;
}

static inline int Pressed(int v)
{
    int r = 0;
    if (v == 0 || v == 1)
        r = 1;
    return r;
}

unsigned char BattleCmd_IsPressed(int k)
{
    unsigned char r = 0;
    switch (k) {
    case 1:
        r = Pressed(g_Pad.btn[PAD_LEFT].pressed);
        break;
    case 2:
        r = Pressed(g_Pad.btn[PAD_UP].pressed);
        break;
    case 3:
        r = Pressed(g_Pad.btn[PAD_RIGHT].pressed);
        break;
    }
    return r;
}

typedef struct BattleCmdView {
    char pad[0x7CD];
    unsigned char active;
    char gap7CE[0xA];
    float time;
} BattleCmdView;

int BattleCmd_ReadInput(int *out, BattleCmdView *cmd)
{
    int done = 0;
    if (BattleCmd_IsPressed(1)) {
        done = 1;
        *out = done;
        ((BattleCmdView *)cmd)->active = 0;
        ((BattleCmdView *)cmd)->time = 0.0f;
    } else if (BattleCmd_IsPressed(2)) {
        *out = 2;
        ((BattleCmdView *)cmd)->active = 0;
        ((BattleCmdView *)cmd)->time = 0.0f;
        done = 1;
    } else if (BattleCmd_IsPressed(3)) {
        *out = 3;
        ((BattleCmdView *)cmd)->active = 0;
        ((BattleCmdView *)cmd)->time = 0.0f;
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
        BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    else if (s == 1) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    } else if (s == 2) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    } else if (s == 3) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    }
}

unsigned int BattleCmd_GetHitKind(int param_1)
{
    unsigned int uVar1;

    uVar1 = 0;
    if (param_1 < 2) {
        if (param_1 > 0) {
            return 1;
        }
    } else {
        if (param_1 < 3) {
            return 2;
        }
        if (param_1 < 4) {
            uVar1 = 3;
        }
    }
    return uVar1;
}

int BattleCmd_IsAttack(int p0)
{
    return ((unsigned int)(p0 ^ 1) < 1);
}

int BattleCmd_IsBreak(int p0)
{
    return ((unsigned int)(p0 ^ 2) < 1);
}

int BattleCmd_IsGuard(int p0)
{
    return ((unsigned int)(p0 ^ 3) < 1);
}

int BattleCmd_IsSkill(int p0)
{
    return (((p0 < 21) ^ 1) & (p0 < 34));
}

int BattleCmd_IsHougu(int p0)
{
    return (((p0 < 32) ^ 1) & (p0 < 34));
}

int BattleCmd_IsNone(int p0)
{
    return ((unsigned int)p0 < 1);
}

struct S {
    char pad[0x15];
    char v[4];
};

void *BattleCmd_FromSkillSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}

unsigned int BattleCmd_MatchesFilter(int param_1, int param_2)
{
    int iVar1;
    unsigned int uVar2;
    uVar2 = 0;
    if ((param_1 == 0) || (param_1 == 5)) {
        uVar2 = 1;
    } else if ((param_1 == 1) && (param_2 == 2)) {
        uVar2 = 1;
    } else if ((param_1 == 2) && (param_2 == 1)) {
        param_1 = param_1;
        uVar2 = 1;
    } else if ((param_1 == 3) && (param_2 == 3)) {
        uVar2 = 1;
    } else if ((param_1 == 4) && ((iVar1 = BattleCmd_IsSkill(param_2), iVar1 != 0))) {
        uVar2 = 1;
    } else if ((param_1 == 6) &&
               ((iVar1, (BattleCmd_IsSkill(param_2) != 0) && ((iVar1 = BattleCmd_IsHougu(param_2), iVar1 == 0))))) {
        uVar2 = 1;
    }
    return uVar2;
}
