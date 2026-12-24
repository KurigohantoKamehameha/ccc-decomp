#include "game/dungeon_select.h"

struct V {
    int a;
    int b;
    bool f;
};

extern "C" void DungeonSelect_SetParam(void *, struct V *);

extern "C" void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect)
{
    struct V t;
    t.a = dungeonSelect->cursor;
    t.b = dungeonSelect->choice;
    t.f = true;
    DungeonSelect_SetParam(dungeonSelect->state, &t);
}
