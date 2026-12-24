#include "game/battle_unit.h"
#include "game/battle.h"
struct Units { BattleUnit *u[4]; BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };

extern "C" {
extern void *g_Sound;
bool Battle_CheckUnitDown(Battle *, int, bool);
int EnemyId_GetKillCount(int);
int BattleUnit_GetCharaId(BattleUnit *);
int EnemyId_GetRank(int, int);
int EnemyId_GetRankForKills(int, int);
void BattleUnit_StartAction(BattleUnit *, int);
int Chara_GetMaxHp(int);
void Chara_SetHp(int, int);
void BattleHud_SetHelpText(void *, const char *, int);
void BattleHud_HideLog(void *);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
}
inline void Se(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" bool Battle_CheckDown(Battle *battle, bool quick)
{
    BattleUnit*w;
    int who;
    int n = 0;
    bool up = 0;
    Units *lp = ((Units *)battle->units);
    int i = 0;
    Units &l = *lp;
    while (1 >= i)
    {
        if (Battle_CheckUnitDown(battle, i, quick))
        {
            n++;
            if (!quick && i == 1 && 1 == n)
            {
                w = l.At(i);
                int v = EnemyId_GetKillCount(w->kind);
                if (v != -1)
                {
                    BattleUnit *u = l.At(i);
                    if (u)
                    {
                        up = EnemyId_GetRank(BattleUnit_GetCharaId(u), u->kind) < (EnemyId_GetRankForKills(BattleUnit_GetCharaId(u), v + 1));
                    }
                }
            }
        }
        i++;
    }
    if (!quick)
    {
        who = -1;
        if (battle->revived[0] && battle->revived[1])
        {
        }
        else
            if (battle->revived[0] && n == 1)
            {
                who = 0;
                l.u[0]->downed = 1;
            }
            else
                if (battle->revived[1] && n == 1)
                {
                    who = 1;
                    l.u[1]->downed = 1;
                }
                else
                    if (2 <= n)
                    {
                        BattleUnit_StartAction(l.u[1], 0);
                        l.u[1]->downed = 1;
                    }
        if (who != -1 && (who == 0 || who == 1))
        {
            BattleUnit *u = l.At(who);
            int hp = Chara_GetMaxHp(((int)u->actor));
            hp = (int)((hp * battle->reviveHpPercent[who]) / 100.0f);
            Chara_SetHp(((int)u->actor), hp);
        }
    }
    bool q_any = n > 0;
    if (!quick && q_any)
    {
        battle->resultFlags |= 1;
        if (up)
        {
            BattleHud_SetHelpText(((void *)battle->hud), 0, 0);
            BattleHud_HideLog(((void *)battle->hud));
            Se(0x4C, 1);
        }
    }
    return q_any;
}
