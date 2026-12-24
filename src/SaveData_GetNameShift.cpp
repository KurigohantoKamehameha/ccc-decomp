#include "game/save_data_funcs.h"

extern "C" unsigned char g_NameShift;

unsigned char SaveData_GetNameShift(void)
{
    return g_NameShift;
}
