#include "game/save_data_funcs.h"

extern "C" unsigned char g_NameShift;

void SaveData_SetNameShift(unsigned char x)
{
    g_NameShift = x;
}
