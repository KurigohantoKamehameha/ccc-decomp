#include "game/file_funcs.h"

extern "C" void *D_08A29A08;

void File_SetHeapPicker(void *f)
{
    D_08A29A08 = f;
}
