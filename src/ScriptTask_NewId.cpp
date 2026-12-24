#include "game/script_task_funcs.h"

extern "C" {
extern int D_08A2A250;

int ScriptTask_NewId(void)
{
    int id;
    while (ScriptTask_FindById(D_08A2A250)) {
        D_08A2A250++;
        if (D_08A2A250 == 0x100)
            D_08A2A250 = 0;
    }
    id = D_08A2A250;
    D_08A2A250++;
    if (D_08A2A250 == 0x100)
        D_08A2A250 = 0;
    return id;
}
}
