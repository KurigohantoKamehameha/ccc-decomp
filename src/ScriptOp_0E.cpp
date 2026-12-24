#include "game/script_context.h"
#include "game/field_obj.h"
#include "game/script.h"
#include "game/script_state.h"
#include "game/collision_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"
#include "game/script_context_globals.h"

extern "C" {
extern Script g_FieldObjScripts[1];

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
        File_Free((void *)(g_FieldObjScripts[g_ScriptContext.object->scriptId].vars[*a]));
        pc = s->pc;
        break;
    case 0x14:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        Collision_Delete((Collision *)*a);
        pc = s->pc;
        break;
    case 0x15:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        Collision_SetEnabled((Collision *)*a, *b != 0);
        pc = s->pc;
        break;
    }
    return pc;
}
}
