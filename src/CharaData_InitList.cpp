#include "game/chara_data_funcs.h"

extern "C" char g_CharaDataList[];
extern "C" int DList_Init(void *);

int CharaData_InitList(int arg0, int arg1, int arg2, int arg3)
{
    return DList_Init(g_CharaDataList);
}
