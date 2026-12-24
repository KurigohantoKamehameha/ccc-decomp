#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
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
