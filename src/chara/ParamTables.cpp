#include "game/atk_data_globals.h"
#include "game/cha_data_globals.h"
#include "game/chara_flag_globals.h"
#include "game/enemy_atk_globals.h"
#include "game/enemy_param_globals.h"
#include "game/file_funcs.h"
#include "game/level_data_funcs.h"
#include "game/level_funcs.h"
#include "game/master_param_globals.h"
#include "game/param_tables_funcs.h"
#include "game/param_tables_globals.h"
#include "game/resident_data_funcs.h"
#include "game/servant_atk_globals.h"
#include "game/servant_param_globals.h"
#include "game/servant_skill_globals.h"
#include "game/skill_data_globals.h"

extern "C" {
extern char s_paramData_ServentParamTbl_bin[1], s_paramData_MasterParamTbl_bin[1], s_paramData_EnemyParamTbl_bin[1],
    s_paramData_AtkDataTbl_bin[1], s_paramData_EnemyAtkTbl_bin[1], s_paramData_MySvtSkillTbl_bin[1],
    s_paramData_ServentAtkTbl_bin[1], s_paramData_SkillDataTbl_bin[1], s_paramData_chaDataTbl_sjis[1],
    s_paramData_chrParamEx_cpxb[1];
}

int Level_GetNextExp(int arg0)
{
    if (arg0 < 0x63) {
        return arg0 * arg0 * 0xA;
    }
    return 0;
}

void ParamTables_Load(void)
{
    g_ServantParamTbl = (char *)File_Load(s_paramData_ServentParamTbl_bin, 0, 0, -1, 0, 0);
    g_MasterParamTbl = (char *)File_Load(s_paramData_MasterParamTbl_bin, 0, 0, -1, 0, 0);
    g_EnemyParamTbl = (char *)File_Load(s_paramData_EnemyParamTbl_bin, 0, 0, -1, 0, 0);
    g_AtkDataTbl = (unsigned char *)(char *)File_Load(s_paramData_AtkDataTbl_bin, 0, 0, -1, 0, 0);
    g_EnemyAtkTbl = (char *)File_Load(s_paramData_EnemyAtkTbl_bin, 0, 0, -1, 0, 0);
    g_MySvtSkillTbl = (char *)File_Load(s_paramData_MySvtSkillTbl_bin, 0, 0, -1, 0, 0);
    g_ServantAtkTbl = (char *)File_Load(s_paramData_ServentAtkTbl_bin, 0, 0, -1, 0, 0);
    g_SkillDataTbl = (unsigned char *)(char *)File_Load(s_paramData_SkillDataTbl_bin, 0, 0, -1, 0, 0);
    g_ChaDataText = (char *)File_Load(s_paramData_chaDataTbl_sjis, 0, 0, -1, 0, 0);

    unsigned int size = 0;
    g_CharaFlagTbl = (CharaFlagEntry *)(char *)File_Load(s_paramData_chrParamEx_cpxb, 0, (int *)&size, -1, 0, 0);
    g_CharaFlagCount = size >> 3;
    int index = 0;
    char *table = g_MySvtSkillTbl;
    char *entry = table + index * 0xA8;
    do {
        g_ServantSkillTables[index] = (SkillTable *)entry;
        entry += 0xA8;
        ++index;
    } while (index < 26);
}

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
}

struct P2 {
    int a;
    int b;
};

extern "C" {
extern struct P2 g_LevelSoundBanks;
extern struct P2 g_LevelEffects;
}

void LevelData_InitGlobal(void)
{
    g_LevelSoundBanks.a = 0;
    g_LevelSoundBanks.b = 0;
    g_LevelEffects.a = 0;
    g_LevelEffects.b = 0;
}

extern "C" {
extern struct P2 g_ResidentEffects;
extern struct P2 g_ResidentSoundBanks;
}

void ResidentData_InitGlobal(void)
{
    g_ResidentEffects.a = 0;
    g_ResidentEffects.b = 0;
    g_ResidentSoundBanks.a = 0;
    g_ResidentSoundBanks.b = 0;
}
