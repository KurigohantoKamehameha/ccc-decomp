#include "game/funcs.h"

extern "C" {
extern int g_DungeonHud;
void Task_SetEnabled(int param_1, unsigned char param_2);

void DungeonHud_PlayMotion2(void)

{
    if (g_DungeonHud != 0) {
        Mob_Play(*(unsigned int *)(g_DungeonHud + 0x48), 0xffffffff, 2, 0);
        Task_SetEnabled(g_DungeonHud, 1);
    }
    return;
}
}
