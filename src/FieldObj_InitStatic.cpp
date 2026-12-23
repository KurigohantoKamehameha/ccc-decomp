#include "game/script.h"

extern "C" Script g_FieldObjScripts[0x20];
extern "C" char D_08A29668[];

extern "C" void __vec_new(void *, int, int, Script *(*)(Script *));
extern "C" void __record_needed_destruction(void *);

extern "C" void FieldObj_InitStatic(void)
{
    __vec_new(g_FieldObjScripts, 0x20, sizeof(Script), Script_Init);
    __record_needed_destruction(D_08A29668);
}
