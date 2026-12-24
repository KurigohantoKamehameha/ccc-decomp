#include "game/funcs.h"
#include "game/layout.h"
struct DungeonMenu;

extern "C" {
extern int DungeonMenu_vtable;
unsigned int Layout_Ctor(Layout *param_1);
int ScrollBar_Ctor(int param_1);

int DungeonMenu_Ctor(DungeonMenu *dungeonMenu)
{
    int param_1 = (int)dungeonMenu;
    Task_Ctor((void *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&DungeonMenu_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    ScrollBar_Ctor(param_1 + 0x100);
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 400) = 0xffffffff;
    *(unsigned int *)(param_1 + 0xb0) = 0;
    return param_1;
}
}
