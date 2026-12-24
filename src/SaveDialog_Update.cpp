#include "game/save_dialog_funcs.h"

extern "C" int sceUtilitySavedataUpdate(int);

int SaveDialog_Update(void)
{
    return sceUtilitySavedataUpdate(2);
}
