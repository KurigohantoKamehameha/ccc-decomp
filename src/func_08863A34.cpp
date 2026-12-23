extern "C" {

#include "game/actor_contributions.h"

struct BattleUnit {
    char pad[0x140];
    unsigned int flags;
    char gap[8];
    int penalty;
};

static inline int SumForSlot(BattleUnit *actor, int slotId, int kind)
{
    Contributions group;
    unsigned int sum = 0;
    group.count = 0;
    int slot = 0;
    do {
        group.sources[slot] = 0;
        group.values[slot] = 0;
        ++slot;
    } while (slot < 2);
    group.count = func_088637A4(actor, group.values, group.sources, slotId, kind);
    int index = 0;
    if (index < group.count) {
        do {
            sum += group.values[index];
            ++index;
        } while (index < group.count);
    }
    return (int)sum;
}

float func_08863A34(BattleUnit *actor, int slot)
{
    BattleUnit *owner = actor;
    unsigned int flat = SumForSlot(owner, slot, 0);
    unsigned int bonus = SumForSlot(owner, slot, 1);
    unsigned int extra = SumForSlot(owner, slot, 9);
    unsigned int reduction = SumForSlot(owner, slot, 5);
    int skill25 = SumForSlot(owner, -1, 25);
    int bonus28 = SumForSlot(owner, -1, 28);
    int penalty = 0;
    if ((unsigned char)((owner->flags & 0x20) != 0))
        penalty = owner->penalty;
    int bonus32 = SumForSlot(owner, -1, 32);
    if (bonus32 <= 0)
        bonus32 = (0u - (bonus28 + skill25));
    unsigned int value = (bonus + flat);
    return (int)(value + extra - reduction + bonus32) + penalty * -0.125f;
}

}
