extern "C" {
#include "game/save.h"
extern void SaveConfig_SetDefaults(SaveConfig *);

void Config_SetDefaults(void)
{
    SaveConfig c;
    SaveConfig_SetDefaults(&c);
    g_Save.config = c;
}

}
