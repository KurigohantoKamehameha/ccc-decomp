#include "game/pending_list.h"
extern "C" {
#include "game/battle.h"
}

extern "C" int func_0886325C(PendingList *owner)
{
    if (owner->entries.size()) {
        Battle *battle = Battle_Get();
        List<PendingEntry>::iterator it;
        it = owner->entries.begin();
        while (it != owner->entries.end()) {
            if ((*it).id == owner->current) {
                if (battle) {
                    it = owner->entries.erase(it);
                }
                return 1;
            }
            it++;
        }
    }
    return 0;
}
