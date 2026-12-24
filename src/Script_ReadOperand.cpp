#include "game/script.h"
#include "game/script_funcs.h"

extern "C" {
int *Script_ReadOperand(Script *s, int *pc, int **out)
{
    switch (pc[0]) {
    case 0:
    case 1:
        *out = &pc[1];
        break;
    case 2:
        *out = (int *)Script_MemRef(s, pc[1] >> 24, pc[1] & 0xFFFFFF);
        break;
    case 3:
        *out = &s->owner->vars[pc[1]];
        break;
    }
    return pc + 2;
}
}
