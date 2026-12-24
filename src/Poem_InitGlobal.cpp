#include "game/poem_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int D_08A2962C;
extern int g_PoemPos;

void Poem_InitGlobal(void)
{
    *((int *)(((signed char *)(&g_PoemPos)) + 4)) = (*((int *)(((signed char *)(&g_PoemPos)) + 0)) = 0);
    __record_needed_destruction(&D_08A2962C, &g_PoemPos);
}
}
