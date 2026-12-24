#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
struct O { char p[0x50]; Layout f50; char padB0[0x7C4]; int f874; unsigned char f878; char q[0xB]; unsigned char f884; char r[3]; int f888; unsigned char f88C; };
extern int g_OptionStageImages[1], g_OptionDifficultyImages[1]; extern char s_opt_stg_00[1], s_opt_stg_03[1], s_opt_stg_05[1], s_opt_stg_06[1], s_opt_stg_07[1];
void OptionMenu_SetStageParts(struct O *o)
{
    Layout_SetPartNamed(&o->f50, s_opt_stg_00, g_OptionStageImages[o->f874]);
    Layout_SetPartNamed(&o->f50, s_opt_stg_03, o->f878 ? 0x13B0012 : 0x13B0013);
    Layout_SetPartNamed(&o->f50, s_opt_stg_05, o->f884 ? 0x13B0014 : 0x13B0015);
    Layout_SetPartNamed(&o->f50, s_opt_stg_06, g_OptionDifficultyImages[o->f888]);
    Layout_SetPartNamed(&o->f50, s_opt_stg_07, o->f88C ? 0x13B0012 : 0x13B0013);
}
