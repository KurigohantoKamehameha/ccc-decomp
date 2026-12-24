#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/dead_end_globals.h"

extern int DeadEnd_LoadPack_method;
int DeadEndState_Ctor();

unsigned int *DeadEnd_Ctor(DeadEnd *end, unsigned int param_2, unsigned int kind)
{
    unsigned int *new_var3;
    unsigned int new_var2;
    int new_var;
    Task_Ctor(end, 0);
    new_var2 = param_2;
    end->vtable = &DeadEnd_vtable;
    new_var3 = end;
    new_var3 = new_var3 + 0x14;
    Surface_Ctor(new_var3);
    DeadEndState_Ctor((char *)&end->state);
    end->alpha = 0;
    end->fadeFrames = new_var2;
    end->kind = kind;
    new_var = g_RootTask;
    Task_AddChild(new_var, (int)end);
    Task_SetPriority((int)end, 7);
    DeadEnd_SetState((char *)&end->state, (unsigned int *)(&DeadEnd_LoadPack_method), '\0');
    if (((int)end->fadeFrames) <= (1 - 1)) {
        end->fadeFrames = 1;
    }
    return end;
}
