#include "game/battle_unit.h"
#include "game/battle.h"
struct Units { BattleUnit *u[4]; BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };

extern "C" {
extern void *g_Sound;
bool func_0884EEFC(Battle *, int, bool);
int EnemyId_GetKillCount(int);
int func_0886D084(BattleUnit *);
int EnemyId_GetRank(int, int);
int EnemyId_GetRankForKills(int, int);
void func_08841760(BattleUnit *, int);
int Chara_GetMaxHp(int);
void Chara_SetHp(int, int);
void func_08857ABC(void *, const char *, int);
void func_08857E60(void *);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
}
inline void Se(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
extern "C" bool func_0884F118(Battle *b, bool quick)
{
    BattleUnit*w;
    int who;
    int n = 0;
    bool up = 0;
    Units *lp = ((Units *)b->units);
    int i = 0;
    Units &l = *lp;
    while (1 >= i)
    {
        if (func_0884EEFC(b, i, quick))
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
                        up = EnemyId_GetRank(func_0886D084(u), u->kind) < (EnemyId_GetRankForKills(func_0886D084(u), v + 1));
                    }
                }
            }
        }
        i++;
    }
    if (!quick)
    {
        who = -1;
        if (b->f3D4[0] && b->f3D4[1])
        {
        }
        else
            if (b->f3D4[0] && n == 1)
            {
                who = 0;
                l.u[0]->f1374 = 1;
            }
            else
                if (b->f3D4[1] && n == 1)
                {
                    who = 1;
                    l.u[1]->f1374 = 1;
                }
                else
                    if (2 <= n)
                    {
                        func_08841760(l.u[1], 0);
                        l.u[1]->f1374 = 1;
                    }
        if (who != -1 && (who == 0 || who == 1))
        {
            BattleUnit *u = l.At(who);
            int hp = Chara_GetMaxHp(((int)u->actor));
            hp = (int)((hp * b->f3D8[who]) / 100.0f);
            Chara_SetHp(((int)u->actor), hp);
        }
    }
    bool q_any = n > 0;
    if (!quick && q_any)
    {
        b->fF0 |= 1;
        if (up)
        {
            func_08857ABC(((void *)b->hud), 0, 0);
            func_08857E60(((void *)b->hud));
            Se(0x4C, 1);
        }
    }
    return q_any;
}
