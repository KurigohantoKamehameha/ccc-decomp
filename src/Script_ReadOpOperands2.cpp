#include "game/script.h"
#include "game/script_funcs.h"

extern "C" {
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b)
{
    switch (pc[1]) {
    case 0:
    case 1:
        *a = &pc[2];
        break;
    case 2:
        *a = (int *)Script_MemRef(s, pc[2] >> 24, pc[2] & 0xFFFFFF);
        break;
    case 3:
        *a = &s->owner->vars[pc[2]];
        break;
    }
    switch (pc[3]) {
    case 0:
    case 1:
        *b = &pc[4];
        break;
    case 2:
        *b = (int *)Script_MemRef(s, pc[4] >> 24, pc[4] & 0xFFFFFF);
        break;
    case 3:
        *b = &s->owner->vars[pc[4]];
        break;
    }
    return pc + 5;
}
}
