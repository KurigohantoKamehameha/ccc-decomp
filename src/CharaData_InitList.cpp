#include "game/chara_data_funcs.h"
#include "game/chara_data_globals.h"

extern "C" int DList_Init(void *);

void CharaData_InitList(void)
{
    DList_Init(((char *)&g_CharaDataList));
}
