#include "game/layout.h"
#include "game/dungeon_next.h"
extern "C" int Layout_PlayMotion(void *, int, int, int);

extern "C" int DungeonNext_Hide(DungeonNext *next)
{
    int result = Layout_PlayMotion(((char *)&next->layout), 0x13, 1, 0);
    next->visible = 0;
    return result;
}
