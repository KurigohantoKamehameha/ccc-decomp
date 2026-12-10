#include "game/save.h"
typedef struct Script { char pad0[8]; int *pc; } Script;
void *func_08957470(void);
void func_0895748C(void *p);
int *ScriptOp_0C(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0:
        {
        int a = pc[1];
        int b = pc[2];
        int c = pc[3];
        g_GameState.f2C = 2;
        g_GameState.f30 = a;
        g_GameState.f8 = b;
        g_GameState.f10 = c;
        }
        func_0895748C(func_08957470());
        s->pc += 4;
        break;
    case 1:
        s->pc = pc + 1;
        break;
    }
    return s->pc;
}
