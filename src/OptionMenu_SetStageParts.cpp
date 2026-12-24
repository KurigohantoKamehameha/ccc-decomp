#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/option_menu.h"

extern "C" {
extern int g_OptionStageImages[1], g_OptionDifficultyImages[1];
extern char s_opt_stg_00[1], s_opt_stg_03[1], s_opt_stg_05[1], s_opt_stg_06[1], s_opt_stg_07[1];

void OptionMenu_SetStageParts(struct OptionMenu *o)
{
    Layout_SetPartNamed(&o->layout, (int)s_opt_stg_00, g_OptionStageImages[o->config.messageSpeed]);
    Layout_SetPartNamed(&o->layout, (int)s_opt_stg_03, o->config.voiceEnabled ? 0x13B0012 : 0x13B0013);
    Layout_SetPartNamed(&o->layout, (int)s_opt_stg_05, o->config.cameraReversed ? 0x13B0014 : 0x13B0015);
    Layout_SetPartNamed(&o->layout, (int)s_opt_stg_06, g_OptionDifficultyImages[o->config.difficulty]);
    Layout_SetPartNamed(&o->layout, (int)s_opt_stg_07, o->config.useSavedData ? 0x13B0012 : 0x13B0013);
}
}
