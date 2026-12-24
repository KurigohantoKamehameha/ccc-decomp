#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
struct O { char p[0x50]; Layout layout; char padB0[0x7C4]; int messageSpeed; unsigned char voiceEnabled; char q[0xB]; unsigned char cameraReversed; char r[3]; int difficulty; unsigned char useSavedData; };
extern int g_OptionStageImages[1], g_OptionDifficultyImages[1]; extern char s_opt_stg_00[1], s_opt_stg_03[1], s_opt_stg_05[1], s_opt_stg_06[1], s_opt_stg_07[1];
void OptionMenu_SetStageParts(struct O *o)
{
    Layout_SetPartNamed(&o->layout, s_opt_stg_00, g_OptionStageImages[o->messageSpeed]);
    Layout_SetPartNamed(&o->layout, s_opt_stg_03, o->voiceEnabled ? 0x13B0012 : 0x13B0013);
    Layout_SetPartNamed(&o->layout, s_opt_stg_05, o->cameraReversed ? 0x13B0014 : 0x13B0015);
    Layout_SetPartNamed(&o->layout, s_opt_stg_06, g_OptionDifficultyImages[o->difficulty]);
    Layout_SetPartNamed(&o->layout, s_opt_stg_07, o->useSavedData ? 0x13B0012 : 0x13B0013);
}
