#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
typedef struct G { char pad0[0x18]; int f18; } G;
extern G g_ScriptContext;
void AreaShape_DeleteById(int a);
int AreaShape_RemoveGroup(int a, int b);
void AreaShape_DeleteByFieldObj(int a);
void AreaShape_SetActive(int a, int b);
int *ScriptOp_1B(Script *s)
{
    int *a;
    int *b;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 10:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        AreaShape_DeleteById(*a);
        break;
    case 11: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = AreaShape_RemoveGroup(*a, *b);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 12:
        AreaShape_DeleteByFieldObj(g_ScriptContext.f18);
        s->pc++;
        break;
    case 13:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        AreaShape_SetActive(*a, *b);
        break;
    }
    return s->pc;
}
