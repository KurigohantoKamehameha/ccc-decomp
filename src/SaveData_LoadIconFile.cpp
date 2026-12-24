#include "game/file_funcs.h"
#include "game/save_data_funcs.h"

extern "C" {
extern char D_08A29B18[1];

void SaveData_LoadIconFile(unsigned int param_1, int param_2, unsigned int param_3)
{
    File_Load(D_08A29B18 + param_2 * 0xff, 0, (int *)param_3, 0xffffffff, 0, 0);
    return;
}
}
