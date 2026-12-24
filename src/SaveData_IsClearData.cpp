#include "game/save_data_funcs.h"

extern "C" unsigned char g_IsClearData;

unsigned char SaveData_IsClearData(void)
{
    return g_IsClearData;
}
