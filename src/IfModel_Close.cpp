#include "game/if_model_funcs.h"
#include "game/if_model_globals.h"

struct B {
    char pad[0x44];
    virtual ~B();
};

void IfModel_Close(void)
{
    if (((B *)g_IfModel)) {
        delete ((B *)g_IfModel);
        g_IfModel = 0;
    }
}
