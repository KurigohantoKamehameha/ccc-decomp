extern "C" {
#include "game/save.h"
#include "game/config_funcs.h"
#include "game/save_config_funcs.h"

void Config_SetDefaults(void)
{
    SaveConfig c;
    SaveConfig_SetDefaults(&c);
    g_Save.config = c;
}
}
