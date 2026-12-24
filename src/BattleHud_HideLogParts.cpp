#include "game/layout.h"

extern "C" char s_damage_pc[];
extern "C" char s_damage_enm[];
extern "C" char s_log_pc_bg[];
extern "C" char s_log_enm_bg[];
extern "C" char s_cmd_pc_00[];
extern "C" char s_cmd_enm_00[];
extern "C" int Layout_ShowPartNamed(Layout *, void*, int);
extern "C" int BattleHud_HideLogParts(int p0){ Layout_ShowPartNamed((Layout *)(p0 + 1152), (&s_damage_pc), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&s_damage_enm), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&s_log_pc_bg), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&s_log_enm_bg), 0); Layout_ShowPartNamed((Layout *)(p0 + 1152), (&s_cmd_pc_00), 0); int r5 = Layout_ShowPartNamed((Layout *)(p0 + 1152), (&s_cmd_enm_00), 0); return r5; }
