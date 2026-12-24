#include "game/unit_events.h"
#include "game/battle_unit_funcs.h"
#include "game/libc_funcs.h"

void BattleUnit_QueueText(BattleUnit *owner, int index, const char *text, int value, int extra)
{
    if (index < 0) {
        return;
    }

    UnitTextEvent item;
    item.frame = index;
    strcpy((char *)item.text, text);
    item.value = value;
    item.cond = extra;
    owner->textEvents.push_back(item);
}
