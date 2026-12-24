#include "game/if_model_funcs.h"
#include "game/mem_funcs.h"
#include "game/if_model_globals.h"

struct T;

void IfModel_Open(int a, int b, int c)
{
    if (!g_IfModel) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            IfModel_Ctor((IfModel *)p, a, b, c);
        }
    }
}
