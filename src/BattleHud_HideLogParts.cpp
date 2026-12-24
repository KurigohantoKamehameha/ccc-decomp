#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/battle_hud_funcs.h"

extern "C" char s_damage_pc[];
extern "C" char s_damage_enm[];
extern "C" char s_log_pc_bg[];
extern "C" char s_log_enm_bg[];
extern "C" char s_cmd_pc_00[];
extern "C" char s_cmd_enm_00[];
extern "C" int Layout_ShowPartNamed(Layout *, void *, int);

int BattleHud_HideLogParts(BattleHud *hud)
{
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (&s_damage_pc), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (&s_damage_enm), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (&s_log_pc_bg), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (&s_log_enm_bg), 0);
    Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (&s_cmd_pc_00), 0);
    int result = Layout_ShowPartNamed((Layout *)((char *)&hud->helpLayout), (&s_cmd_enm_00), 0);
    return result;
}
