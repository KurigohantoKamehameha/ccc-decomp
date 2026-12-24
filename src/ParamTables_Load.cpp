#include "game/file_funcs.h"
#include "game/param_tables_funcs.h"

extern "C" {
extern char s_paramData_ServentParamTbl_bin[1], s_paramData_MasterParamTbl_bin[1], s_paramData_EnemyParamTbl_bin[1],
    s_paramData_AtkDataTbl_bin[1], s_paramData_EnemyAtkTbl_bin[1];
extern char s_paramData_MySvtSkillTbl_bin[1], s_paramData_ServentAtkTbl_bin[1], s_paramData_SkillDataTbl_bin[1],
    s_paramData_chaDataTbl_sjis[1], s_paramData_chrParamEx_cpxb[1];
extern char *g_ServantParamTbl, *g_MasterParamTbl, *g_EnemyParamTbl, *g_AtkDataTbl;
extern char *g_EnemyAtkTbl, *g_MySvtSkillTbl, *g_ServantAtkTbl, *g_SkillDataTbl;
extern char *g_ChaDataText, *g_CharaFlagTbl;
extern unsigned int g_CharaFlagCount;
extern char *g_ServantSkillTables[1];

void ParamTables_Load(void)
{
    g_ServantParamTbl = (char *)File_Load(s_paramData_ServentParamTbl_bin, 0, 0, -1, 0, 0);
    g_MasterParamTbl = (char *)File_Load(s_paramData_MasterParamTbl_bin, 0, 0, -1, 0, 0);
    g_EnemyParamTbl = (char *)File_Load(s_paramData_EnemyParamTbl_bin, 0, 0, -1, 0, 0);
    g_AtkDataTbl = (char *)File_Load(s_paramData_AtkDataTbl_bin, 0, 0, -1, 0, 0);
    g_EnemyAtkTbl = (char *)File_Load(s_paramData_EnemyAtkTbl_bin, 0, 0, -1, 0, 0);
    g_MySvtSkillTbl = (char *)File_Load(s_paramData_MySvtSkillTbl_bin, 0, 0, -1, 0, 0);
    g_ServantAtkTbl = (char *)File_Load(s_paramData_ServentAtkTbl_bin, 0, 0, -1, 0, 0);
    g_SkillDataTbl = (char *)File_Load(s_paramData_SkillDataTbl_bin, 0, 0, -1, 0, 0);
    g_ChaDataText = (char *)File_Load(s_paramData_chaDataTbl_sjis, 0, 0, -1, 0, 0);

    unsigned int size = 0;
    g_CharaFlagTbl = (char *)File_Load(s_paramData_chrParamEx_cpxb, 0, (int *)&size, -1, 0, 0);
    g_CharaFlagCount = size >> 3;
    int index = 0;
    char *table = g_MySvtSkillTbl;
    char *entry = table + index * 0xA8;
    do {
        g_ServantSkillTables[index] = entry;
        entry += 0xA8;
        ++index;
    } while (index < 26);
}
}
