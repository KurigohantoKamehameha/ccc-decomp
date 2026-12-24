#include "game/funcs.h"

extern "C" {
extern int g_ServantParamTbl;
extern int g_ServantAtkTbl;
extern int g_MasterParamTbl;
extern int g_EnemyParamTbl;
extern int g_AtkDataTbl;
extern int g_EnemyAtkTbl;
extern int g_MySvtSkillTbl;
extern int g_SkillDataTbl;
extern int g_ChaDataText;
extern int g_CharaFlagTbl;
extern int g_CharaFlagCount;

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
    return;
}
}
