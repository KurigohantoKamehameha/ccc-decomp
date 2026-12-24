#include "game/if_model_funcs.h"
#include "game/mem_funcs.h"

struct T;
extern "C" struct T *g_IfModel;

void IfModel_Open(int a, int b, int c)
{
    if (!g_IfModel) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            IfModel_Ctor((IfModel *)p, a, b, c);
        }
    }
}
