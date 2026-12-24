#include "game/save_data_funcs.h"

extern "C" unsigned char g_IsClearData;

void SaveData_SetIsClearData(unsigned char x)
{
    g_IsClearData = x;
}
