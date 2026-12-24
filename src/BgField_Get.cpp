#include "game/bg_field_funcs.h"

extern "C" int g_BgField;

int BgField_Get(void)
{
    return g_BgField;
}
