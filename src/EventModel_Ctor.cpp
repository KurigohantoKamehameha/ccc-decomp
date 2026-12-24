#include "game/funcs.h"

extern "C" {
extern int g_RootTask;
extern int EventModel_vtable;
unsigned int *memset(unsigned int *param_1, unsigned char param_2, unsigned int param_3);

int EventModel_Ctor(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5)

{
    Task_Ctor((void *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&EventModel_vtable;
    *(unsigned int *)(param_1 + 0x48) = 0;
    *(unsigned int *)(param_1 + 0x4c) = 0;
    *(unsigned int *)(param_1 + 0x50) = param_2;
    *(unsigned int *)(param_1 + 0x54) = param_3;
    *(unsigned int *)(param_1 + 0x58) = param_4;
    *(unsigned int *)(param_1 + 0x68) = param_5;
    memset((unsigned int *)(param_1 + 0x6c), 0, 0xff);
    Task_AddChild(g_RootTask, param_1);
    return param_1;
}
}
