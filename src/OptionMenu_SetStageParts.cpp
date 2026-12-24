#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/option_menu.h"

extern "C" {
extern int g_OptionStageImages[1], g_OptionDifficultyImages[1];
extern char s_opt_stg_00[1], s_opt_stg_03[1], s_opt_stg_05[1], s_opt_stg_06[1], s_opt_stg_07[1];

void OptionMenu_SetStageParts(OptionMenu *optionMenu)
{
    Layout_SetPartNamed(&optionMenu->layout, (int)s_opt_stg_00, g_OptionStageImages[optionMenu->config.messageSpeed]);
    Layout_SetPartNamed(&optionMenu->layout, (int)s_opt_stg_03, optionMenu->config.voiceEnabled ? 0x13B0012 : 0x13B0013);
    Layout_SetPartNamed(&optionMenu->layout, (int)s_opt_stg_05, optionMenu->config.cameraReversed ? 0x13B0014 : 0x13B0015);
    Layout_SetPartNamed(&optionMenu->layout, (int)s_opt_stg_06, g_OptionDifficultyImages[optionMenu->config.difficulty]);
    Layout_SetPartNamed(&optionMenu->layout, (int)s_opt_stg_07, optionMenu->config.useSavedData ? 0x13B0012 : 0x13B0013);
}
}
