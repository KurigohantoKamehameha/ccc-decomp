#include "game/pending_list.h"

extern "C" int func_088633A8(PendingList *owner, PendingEntry *best)
{
    int found = 0;
    if (!owner->entries.size()) {
        return 0;
    }
    List<PendingEntry>::iterator it;
    it = owner->entries.begin();
    while (it != owner->entries.end()) {
        if (best->id == -1 || (*it).id < best->id) {
            *best = *it;
            found = 1;
        }
        ++it;
    }
    return found;
}
