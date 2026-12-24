#include "game/save.h"

extern "C" void Save_FillServantHpMp(void)
{
    g_Save.servantHp = g_Save.servantMaxHp;
    g_Save.servantMp = g_Save.servantMaxMp;
}
