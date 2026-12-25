extern "C" {
#include "game/save.h"
#include "game/config_funcs.h"
#include "game/save_config_funcs.h"

void Config_SetDefaults(void)
{
    SaveConfig config;
    SaveConfig_SetDefaults(&config);
    g_Save.config = config;
}
}
