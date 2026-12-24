#include "game/unit_events.h"

extern "C" char *strcpy(char *, const char *);

extern "C" void BattleUnit_QueueText(BattleUnit *owner, int index, const char *text, int value, int extra)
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
