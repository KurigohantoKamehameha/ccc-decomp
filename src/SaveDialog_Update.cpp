#include "game/save_dialog_funcs.h"

extern "C" int sceUtilitySavedataUpdate(int);

void SaveDialog_Update(void)
{
    sceUtilitySavedataUpdate(2);
}
