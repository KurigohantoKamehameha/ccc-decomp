#include "game/dungeon_select.h"
#include "game/dungeon_select_funcs.h"

struct V {
    int a;
    int b;
    bool f;
};

void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect)
{
    struct V t;
    t.a = dungeonSelect->cursor;
    t.b = dungeonSelect->choice;
    t.f = true;
    DungeonSelect_SetParam(dungeonSelect->state, &t);
}
