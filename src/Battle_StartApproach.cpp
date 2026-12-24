#include "game/battle_movement.h"

struct MovingUnit {
    char pad00[0x30];
    UnitPosition position;
    char pad40[0xF0];
    float speed;
    int frames;
};

extern "C" {
int BattleUnit_IsServant(BattleUnit *);
float Chara_GetHpPercent(struct Actor *);
void BattleUnit_PlayVoice(BattleUnit *, int, int);
int rand(void);

struct Random {
    unsigned state;

    Random() : state(rand()) {}

    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

void Battle_StartApproach(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit_Show(units[0], 0, 3, 0);
    BattleUnit_Show(units[0], 1, 2, 0);
    MovingUnit *first = (MovingUnit *)units[0];
    UnitPosition position(first->position);
    g_BattleBasePositions[0] = position;
    first = (MovingUnit *)units[0];
    first->speed = 8.0f;
    first->frames = 10;
    BattleUnit_Show(units[1], 0, 0, 0);
    BattleUnit_Show(units[1], 0, 2, 0);
    if (!BattleUnit_IsServant(units[0]))
        return;
    BattleUnit *selected = 0;
    if (BattleUnit_IsServant(units[1])) {
        Random random;
        if (random.Next() % 3 == 0) {
            if (Chara_GetHpPercent(units[1]->actor) >= 30.0f)
                selected = units[1];
            else if (Chara_GetHpPercent(units[0]->actor) >= 30.0f)
                selected = units[0];
        } else if (Chara_GetHpPercent(units[0]->actor) >= 30.0f) {
            selected = units[0];
        }
    } else if (Chara_GetHpPercent(units[0]->actor) >= 30.0f) {
        selected = units[0];
    }
    if (selected)
        BattleUnit_PlayVoice(selected, 19, 0);
}
}
