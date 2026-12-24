#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_funcs.h"

struct BattleView : Battle {
    bool Flag(int m) { return (flags & m) != 0; }
};

extern "C" {
float Chara_GetHpPercent(int);
int Chara_GetSkill(int, int, int, int);
}

bool Battle_CanUseHougu(int i)
{
    BattleView *b = ((BattleView *)Battle_Get());
    if (!b)
        return 0;
    bool r = 1;
    if (i == 0) {
        BattleUnit *u = b->units.At(i);
        if (!u)
            r = 0;
        else {
            int turn = b->turn + 1;
            bool lock = b->Flag(0x80) || b->Flag(0x100);
            BattleSide *sd = b->side;
            int busy = (i + sd)->houguCount != 0;
            bool idle = !(u->houguUses | busy);
            BattleUnitArray &l = b->units;
            BattleUnit *e = l.u[1];

            switch (u->kind) {
            case 0x11:
                if (e->kind == 0x97)
                    r = idle;
                else
                    r = (turn > 3 && idle) ? !lock : 0;
                break;
            case 0x12:
                if (e->kind == 0x97)
                    r = idle;
                else
                    r = (u->chargeLevel > 5 && u->chargeLevel != 10 && !busy && idle) ? !lock : 0;
                break;
            case 0x13:
                if (e->kind == 0x97)
                    r = idle;
                else
                    r = ((int)u->uses > 8 && !busy && idle) ? !lock : 0;
                break;
            case 0x14:
                bool q = idle;
                if (e->kind != 0x97) {
                    int low = (turn > 4 && ((int *)u->foe) && Chara_GetHpPercent(*((int *)u->foe)) < 30.0f) ? 1 : 0;
                    q = low & !busy & (idle != 0);
                }
                r = q;
                break;
            case 0x26: {
                int low = Chara_GetHpPercent(((int)u->actor)) <= 50.0f;
                r = low & !busy & (idle != 0);
                break;
            }
            }
        }
        if (r)
            r = Chara_GetSkill(((int)u->actor), 10, 1, 0) != -1;
    }
    return r;
}
