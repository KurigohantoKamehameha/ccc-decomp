#include "game/file_funcs.h"
#include "game/param_tables_funcs.h"
#include "game/atk_data_globals.h"
#include "game/cha_data_globals.h"
#include "game/chara_flag_globals.h"
#include "game/enemy_atk_globals.h"
#include "game/enemy_param_globals.h"
#include "game/master_param_globals.h"
#include "game/param_tables_globals.h"
#include "game/servant_atk_globals.h"
#include "game/servant_param_globals.h"
#include "game/skill_data_globals.h"

extern "C" {

void ParamTables_Free(void)
{
    g_CharaFlagCount = 0;
    File_Free((void *)g_CharaFlagTbl);
    File_Free((void *)g_ServantParamTbl);
    File_Free((void *)g_MasterParamTbl);
    File_Free((void *)g_EnemyParamTbl);
    File_Free((void *)g_AtkDataTbl);
    File_Free((void *)g_EnemyAtkTbl);
    File_Free((void *)g_MySvtSkillTbl);
    File_Free((void *)g_ServantAtkTbl);
    File_Free((void *)g_SkillDataTbl);
    File_Free((void *)g_ChaDataText);
    return;
}
}
