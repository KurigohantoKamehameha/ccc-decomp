#include "game/script.h"
#include "game/script_funcs.h"

extern "C" {
int *Script_ReadOpOperand(Script *s, int *pc, int **out)
{
    switch (pc[1]) {
    case 0:
    case 1:
        *out = &pc[2];
        break;
    case 2:
        *out = (int *)Script_MemRef(s, pc[2] >> 24, pc[2] & 0xFFFFFF);
        break;
    case 3:
        *out = &s->owner->vars[pc[2]];
        break;
    }
    return pc + 3;
}
}
