#include "game/battle.h"
#include "game/battle_hud.h"

struct Pd {
    char _0[0x3C];
    int pressed6;
    char _1[0x14];
    int pressed9;
};
struct Snd;

struct Ie {
    int v;
};

struct Ix2 {
    char p[0x104];

    union {
        int f104[7];
        Ie w[7];

        struct {
            int v[7];
        } a;
    };
};

struct Iv {
    int v[256];
};

struct Iw {
    int v[2];
};

struct BattleHudView : BattleHud {
    void Clr(int i)
    {
        supportMarks[i].on = 0;
        supportMarks[i].time = 0;
    }

    bool On() const { return supportFlags & 1; }
};

extern "C" {
extern Pd g_Pad;
extern Snd *g_Sound;
int BattleHud_IsCmdPanelDone(BattleHudView *);
int Battle_IsFoeFlagged(void);
void BattleHud_OpenDialog(BattleHudView *);
int BattleHud_GetDialogResult(BattleHudView *);
void Battle_Finish(Battle *);
void Sound_PlaySeIndex(Snd *, int, bool, void *, int, int);
void BattleHud_OpenCmdPanel(BattleHudView *, int, int, int, int);
void Battle_ResolveFoeCmd(Battle *, int *, int *, int);
int Battle_TryChangeCmd(Battle *, int, int *, int);
int Pad_IsFastRepeat(Pd *, int);
int BattleCmd_IsHougu(int);
int Battle_GetCmdMpCost(Battle *, int, int);
}

inline bool P3C(const Pd &p)
{
    return p.pressed6 == 0;
}

inline bool P54(const Pd &p)
{
    return p.pressed9 == 0;
}

inline void Se(int n, bool c = true)
{
    Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40);
}

inline void Ad(int &a, int v)
{
    a += v;
}

inline int Low(int v)
{
    int r = 0;
    bool n = v < 0;
    if (!n)
        r = v;
    return r;
}

extern "C" int Battle_UpdateCmdSelect(Battle *battle)
{
    int res = 0;
    if (!((BattleHudView *)battle->hud))
        return res;
    if (BattleHud_IsCmdPanelDone((BattleHudView *)battle->hud))
        return 1;
    if (((BattleHudView *)battle->hud)->cmdPanelKind == 3)
        return res;
    switch (battle->cmdSelectStep) {
    case 0:
        if (P3C(g_Pad)) {
            if (battle->actionIdx >= 6)
                Se(7);
            else if (Battle_IsFoeFlagged() == 1 && !((BattleHudView *)battle->hud)->On()) {
                BattleHud_OpenDialog((BattleHudView *)battle->hud);
                battle->cmdSelectStep++;
                return res;
            } else if (!Battle_IsFoeFlagged() && !((BattleHudView *)battle->hud)->On())
                Se(7);
        }
        break;
    case 1:
        int r = BattleHud_GetDialogResult((BattleHudView *)battle->hud);
        if (r > 0) {
            battle->resultFlags |= 4;
            Battle_Finish(battle);
            return 1;
        }
        if (r < 0)
            battle->cmdSelectStep = 0;
        return res;
    }
    int *c = &battle->actionIdx;
    bool ok = false;
    bool top = false;
    int v = 0;
    if (*c >= 6) {
        if (P54(g_Pad) && !((BattleHudView *)battle->hud)->On()) {
            BattleHud_OpenCmdPanel(((BattleHudView *)battle->hud), 3, 1, 0, 1);
            for (int i = 0; i < 6; i++)
                Battle_ResolveFoeCmd(battle, ((int *)&battle->side), &battle->side[1].cmd[0], i);
            Se(4);
        } else
            ok = 1;
    } else {
        int d = 0;
        if (!((BattleHudView *)battle->hud)->On())
            d = Battle_TryChangeCmd(battle, v, ((int *)&battle->side), *c);
        if (d)
            *c += d;
        else
            ok = 1;
        if (*c >= 6) {
            top = 1;
            BattleHud_OpenCmdPanel(((BattleHudView *)battle->hud), 2, 1, 0, 1);
        }
    }
    if (ok && Pad_IsFastRepeat(&g_Pad, 0xA) && !((BattleHudView *)battle->hud)->On()) {
        if (*c < 6) {
            if (*c == 0 && ((Iv *)&((Iv *)battle)->v[*c])->v[0x41] == 0) {
                if (battle->side[0].supportAction == *c && ((Iv *)battle)->v[0x7F] != -1)
                    Se(5);
            } else
                Se(5);
            if (BattleCmd_IsHougu(battle->side[0].cmd[*c])) {
                if (battle->side[0].houguCount > 0)
                    battle->side[0].houguCount--;
            }
            v = Battle_GetCmdMpCost(battle, v, *c);
            Battle *b = Battle_Get();
            if (b)
                Ad(b->side[0].mpUsed, -v);
            battle->side[0].cmd[*c] = 0;
            if (battle->side[0].supportAction == *c)
                ((Iv *)battle)->v[0x7F] = -1;
            ((BattleHudView *)battle->hud)->Clr(*c);
        }
        *c = *c - 1;
        *c = Low(*c);
        if (*c == 5) {
            BattleHud_OpenCmdPanel(((BattleHudView *)battle->hud), 2, 1, 1, 1);
            Se(5);
        }
    }
    if (*c >= 6 && top) {
        *c = 6;
        battle->side[0].pickedCmd = 0;
    }
    return res;
}
