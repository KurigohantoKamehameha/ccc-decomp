#include "game/script_context.h"
#include "game/field_obj.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
#include "game/script_state.h"

extern "C" {
extern ScriptContext g_ScriptContext;
extern Script g_FieldObjScripts[1];
int strlen(const char *s);
void Collision_Delete(int a);
void Collision_SetEnabled(int a, unsigned char b);

int *ScriptOp_0E(Script *s)
{
    int *pc = s->pc;
    int *a;
    int *b;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n = strlen(s->str + 4) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        s->pc = pc;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        File_Free(g_FieldObjScripts[g_ScriptContext.object->scriptId].vars[*a]);
        pc = s->pc;
        break;
    case 0x14:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        Collision_Delete(*a);
        pc = s->pc;
        break;
    case 0x15:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        Collision_SetEnabled(*a, *b != 0);
        pc = s->pc;
        break;
    }
    return pc;
}
}
