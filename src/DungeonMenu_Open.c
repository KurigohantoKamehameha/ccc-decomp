#include "game/funcs.h"
#include "game/protos.h"
#include "game/dungeon_menu.h"
extern const char D_089BBA68[1];
extern DungeonMenu *g_DungeonMenu;
extern void Mob_MoveRootParts(void *, float *);
extern void Mob_SetPriority(void *, int);
extern void DungeonMenu_Ctor(DungeonMenu *);
extern void DungeonMenu_SetupMob(DungeonMenu *);

void DungeonMenu_Open(void)
{
    float pos[4];
    DungeonMenu *result;
    DungeonMenu *s;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0;
    LayoutRes_Load(D_089BBA68, 0x31, 1);
    Mob_MoveRootParts(LayoutRes_Get(0x31, 1), pos);
    Mob_SetFrame(LayoutRes_Get(0x31, 1), 25);
    Mob_SetPriority(LayoutRes_Get(0x31, 1), 5);
    result = 0;
    s = Mem_New(sizeof(DungeonMenu));
    if (s) {
        DungeonMenu_Ctor(s);
        result = s;
    }
    g_DungeonMenu = result;
    DungeonMenu_SetupMob(result);
}
