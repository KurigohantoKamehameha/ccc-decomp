#include "game/layout.h"
#include "game/dungeon_next.h"
extern "C" int Layout_PlayMotion(void *, int, int, int);
extern "C" int DungeonNext_Hide(DungeonNext* p0){ int r0 = Layout_PlayMotion(((char*)p0 + 80), 0x13, 0x1, 0); p0->visible = 0; return r0; }
