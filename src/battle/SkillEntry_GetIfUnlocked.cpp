#include "game/skill_entry_funcs.h"

struct Item {
    short id, count;
};

struct Rec {
    short v[5];
    short id, count;
    short w[3];
};

int SkillEntry_GetIfUnlocked(Item *item, int n, unsigned char any)
{
    Rec it;
    short a = item->id, b = item->count;
    it.id = a;
    it.count = b;
    int r = -1;
    if (it.id != -1) {
        if (it.count > 0) {
            if (n < it.count && !any)
                return r;
            r = it.id;
        } else
            r = it.id;
    }
    return r;
}
