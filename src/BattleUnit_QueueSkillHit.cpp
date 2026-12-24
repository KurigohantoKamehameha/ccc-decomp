#include "game/unit_events.h"
#include "game/battle.h"
extern "C" {
void Battle_ApplySkillHit(Battle *, BattleUnit *);
int Battle_IsSkillClashFor(int, int);
}

extern "C" void BattleUnit_QueueSkillHit(BattleUnit *unit, int kind, int a, int b, int c, int d, int e, unsigned char f)
{
    UnitMessage m;
    UnitMessageVec z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    m.position = z;
    m.mode = 0;
    m.frame = kind;
    m.source = (int)unit;
    m.sound = a;
    m.bone = b;
    m.effect = c;
    m.addsEffect = e;
    m.action = d;
    m.applies = f;
    if (kind <= 0) {
        *(UnitMessage *)&unit->skillHitFrame = m;
        Battle *bt = Battle_Get();
        if (bt)
            Battle_ApplySkillHit(bt, unit);
    } else
        unit->messages.push_back(m);
    Battle *bt = Battle_Get();
    if (bt) {
        int i;
        int *cmds = bt->actions;
        int c = bt->actionIdx[cmds];
        if (c == 9 || c == 10) {
            if (!Battle_IsSkillClashFor(unit->side, 0)) {
                i = unit->foe->side;
                int *v = bt->helpKinds;
                if (kind < v[i])
                    bt->helpKinds[i] = kind;
            }
        } else if (c == 11 || c == 12) {
            if (!Battle_IsSkillClashFor(unit->side, 1)) {
                i = unit->foe->side;
                int *v = bt->helpKinds;
                if (kind - 0x89 < v[i])
                    bt->helpKinds[i] = kind - 0x89;
            }
        }
    }
}
