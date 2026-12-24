#include "game/funcs.h"
#include "game/layout.h"

extern "C" {
extern int Choice_vtable;
unsigned int Layout_Ctor(Layout *param_1);
unsigned int *memset(unsigned int *param_1, unsigned char param_2, unsigned int param_3);

int Choice_Ctor(int param_1)

{
    Task_Ctor((void *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Choice_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    *(unsigned int *)(param_1 + 0xb0) = 0;
    *(unsigned int *)(param_1 + 0xb4) = 0;
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 0xbc) = 6;
    memset((unsigned int *)(param_1 + 0xc0), 0, 0x1c0);
    memset((unsigned int *)(param_1 + 0x280), 0, 7);
    return param_1;
}
}
