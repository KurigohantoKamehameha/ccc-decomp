#include "game/save.h"

extern "C" void Save_FillMasterMp(void)
{
    g_Save.masterMp = g_Save.masterMaxMp;
}
