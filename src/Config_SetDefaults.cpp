extern "C" {
#include "game/save.h"
extern void func_08806F90(SaveConfig *);

void Config_SetDefaults(void)
{
    SaveConfig c;
    func_08806F90(&c);
    g_Save.config = c;
}

}
