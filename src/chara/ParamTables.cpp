#include "game/unsized.h"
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
extern char s_paramData_ServentParamTbl_bin[UNSIZED], s_paramData_MasterParamTbl_bin[UNSIZED],
    s_paramData_EnemyParamTbl_bin[UNSIZED], s_paramData_AtkDataTbl_bin[UNSIZED], s_paramData_EnemyAtkTbl_bin[UNSIZED],
    s_paramData_MySvtSkillTbl_bin[UNSIZED], s_paramData_ServentAtkTbl_bin[UNSIZED],
    s_paramData_SkillDataTbl_bin[UNSIZED], s_paramData_chaDataTbl_sjis[UNSIZED], s_paramData_chrParamEx_cpxb[UNSIZED];
}

int Level_GetNextExp(int level)
{
    if (level < 99)
        return level * level * 10;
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
    File_Free(g_CharaFlagTbl);
    File_Free(g_ServantParamTbl);
    File_Free(g_MasterParamTbl);
    File_Free(g_EnemyParamTbl);
    File_Free(g_AtkDataTbl);
    File_Free(g_EnemyAtkTbl);
    File_Free(g_MySvtSkillTbl);
    File_Free(g_ServantAtkTbl);
    File_Free(g_SkillDataTbl);
    File_Free(g_ChaDataText);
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
