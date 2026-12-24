#include "game/dungeon_select.h"

struct V {
    int a;
    int b;
    bool f;
};

extern "C" void DungeonSelect_SetParam(void *, struct V *);

extern "C" void DungeonSelect_CommitSelection(struct DungeonSelect *s)
{
    struct V t;
    t.a = s->cursor;
    t.b = s->choice;
    t.f = true;
    DungeonSelect_SetParam(s->state, &t);
}
