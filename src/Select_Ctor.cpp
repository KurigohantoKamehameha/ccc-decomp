#include "game/funcs.h"
#include "game/layout.h"
#include "game/select_funcs.h"

extern "C" {
extern int Select_vtable;
unsigned int Layout_Ctor(Layout *param_1);

int Select_Ctor(int param_1)
{
    Task_Ctor((void *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Select_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    *(unsigned int *)(param_1 + 0x4c) = 0;
    *(unsigned int *)(param_1 + 0xb0) = 0xffffffff;
    *(unsigned int *)(param_1 + 0xb4) = 0;
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 0x48) = 0;
    return param_1;
}
}
