#include "game/save.h"
#include "game/script.h"

extern "C" {
void *GameFlow_Get(void);
void GameFlow_RequestNext(void *p);

int *ScriptOp_0C(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int a = pc[1];
        int b = pc[2];
        int c = pc[3];
        g_GameState.nextState = 2;
        g_GameState.demoId = a;
        g_GameState.nextArea = b;
        g_GameState.entryPoint = c;
    }
        GameFlow_RequestNext(GameFlow_Get());
        s->pc += 4;
        break;
    case 1:
        s->pc = pc + 1;
        break;
    }
    return s->pc;
}
}
