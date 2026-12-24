#include "game/common_ui_funcs.h"

extern "C" int g_CommonMotionPaks[1];

int CommonUi_GetMotionPak(int i)
{
    return g_CommonMotionPaks[i];
}
