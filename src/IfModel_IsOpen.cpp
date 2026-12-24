#include "game/if_model_funcs.h"

extern "C" int g_IfModel;

int IfModel_IsOpen(void)
{
    return g_IfModel != 0;
}
