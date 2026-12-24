#include "game/chara_data_funcs.h"

extern "C" char g_CharaDataList[];
extern "C" int DList_Init(void *);

void CharaData_InitList(void)
{
    DList_Init(g_CharaDataList);
}
