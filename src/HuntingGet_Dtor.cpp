#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
extern "C" char HuntingGet_vtable[1];
extern "C" void *g_HuntingGet;

void HuntingGet_Dtor(HuntingGet *huntingGet, int f)
{
    if (huntingGet) {
        huntingGet->vtable = HuntingGet_vtable;
        HuntingGet_Unload(huntingGet);
        g_HuntingGet = 0;
        Task_Dtor((Task *)huntingGet, 0);
        if (f & 1)
            Mem_Free(huntingGet);
    }
}
