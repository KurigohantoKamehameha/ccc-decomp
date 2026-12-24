#include "game/save.h"
struct S1 { char pad0[0x54]; int f54; };
extern "C" void Save_SetDifficulty(int difficulty)
{
    if (difficulty < 0) {
        return;
    }
    if ((difficulty < 3) == 0) {
        return;
    }
    g_Save.config.difficulty = difficulty;
}
