#include "game/battle.h"
#include "game/rng.h"

extern "C" {

int Story_IsEarly(void);
int Flag_Get(int);
int Chara_GetHp(struct Actor *);
int Chara_GetMaxHp(struct Actor *);
float BattleUnit_GetHpPercent(const float &, const float &);
int CharaSound_PlaySe(int, int, int, int, int);

inline BattleSide *Sd(Battle *b, int i)
{
    BattleSide *p = b->side;
    return &p[i];
}

int BattleUnit_PlayActionVoice(BattleUnit *unit, int mode)
{
    int k = unit->kind;
    int res = -1, id = res;
    bool sv = k == 0x11 || k == 0x12 || k == 0x13 || k == 0x14;
    int alt = Story_IsEarly();
    if (sv && Flag_Get(0x41))
        return res;
    Rng r;
    switch (mode) {
    case 0:
        if (sv) {
            int t[3] = {0, 1, 2};
            int n = 3;
            id = t[r.Next() % n];
        } else
            id = 0;
        break;
    case 1:
        id = 3;
        break;
    case 2:
        id = 4;
        break;
    case 3:
        if (sv)
            id = alt ? 5 : 6;
        else
            id = 5;
        break;
    case 12:
        if (sv)
            id = alt ? 0x27 : 0x28;
        break;
    case 4:
        if (sv) {
            int t[2] = {7, 8};
            int n = 2;
            id = t[r.Next() % n];
        } else
            id = 7;
        break;
    case 13:
        if (sv)
            id = 9;
        break;
    case 5:
        if (sv) {
            int t[5] = {0, 1, 2, 10, 11};
            int n = 5;
            id = t[r.Next() % n];
        } else {
            int t[2] = {10, 0};
            int n = 2;
            id = t[r.Next() % n];
        }
        break;
    case 14:
        if (sv)
            id = 0xC;
        break;
    case 6:
        if (sv) {
            int t[3] = {13, 14, 15};
            int n = 3;
            id = t[r.Next() % n];
        } else
            id = 13;
        break;
    case 7: {
        bool low = false;
        Battle *b = Battle_Get();
        if (b && unit->side < 2) {
            if (unit->side < 2) {
                int hp = Sd(b, unit->side)->startHp;
                int cur = Chara_GetHp(unit->actor);
                if (cur < hp) {
                    int max = Chara_GetMaxHp(unit->actor);
                    float p = BattleUnit_GetHpPercent((float)(hp - cur), (float)max);
                    if (sv && p >= 25.0f)
                        low = true;
                    else if (!sv && p >= 5.0f)
                        low = true;
                }
            } else
                low = false;
        }
        if (low)
            id = 0x13;
        else if (sv) {
            int t[3] = {16, 17, 18};
            int n = 3;
            id = t[r.Next() % n];
        } else {
            int t[2] = {16, 17};
            int n = 2;
            id = t[r.Next() % n];
        }
        break;
    }
    }
    if (id != -1)
        res = CharaSound_PlaySe(unit->kind, id, 0, 0x7F, 0x40);
    return res;
}
}
