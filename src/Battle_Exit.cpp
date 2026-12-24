#include "game/battle_effect_funcs.h"
#include "game/battle_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"

struct T {
    char p0[0x44];
    void *vt;
};

extern "C" char Battle_vtable[1];

void Battle_Exit(void *battle, int f)
{
    if ((T *)battle) {
        ((T *)battle)->vt = (void *)Battle_vtable;
        Battle_Cleanup((Battle *)((T *)battle));
        BattleEffect_Close();
        Battle_ReleaseMemory();
        Battle_ClearGlobal();
        Task_Dtor((Task *)((T *)battle), 0);
        if (f & 1)
            Mem_Free((T *)battle);
    }
}
