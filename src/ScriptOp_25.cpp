#include "game/funcs.h"
#include "game/script.h"

extern "C" {
typedef struct Cell
{
    int v;
    char p[20];
} Cell;

typedef struct Grid
{
    char pad[0x150];
    Cell c[1][20];
} Grid;

void RenderTask_StartWave(Script *s, int a, int b, int c, int d, int e, int f, int mode);

int *ScriptOp_25(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        int f = Script_Arg(s, s->pc[6]);
        RenderTask_StartWave(s, a, b, c, d, e, f, 0);
        pc = s->pc + 7;
        s->pc = pc;
        break;
    }
    case 1: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        int f = Script_Arg(s, s->pc[6]);
        RenderTask_StartWave(s, a, b, c, d, e, f, 1);
        pc = s->pc + 7;
        s->pc = pc;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        int f = Script_Arg(s, s->pc[6]);
        RenderTask_StartWave(s, a, b, c, d, e, f, 2);
        pc = s->pc + 7;
        s->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        ((Grid *)s->owner->tasks)->c[i][j].v = 0;
        pc = s->pc + 3;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
}
