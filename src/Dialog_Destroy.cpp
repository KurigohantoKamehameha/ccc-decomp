#include "game/dialog_funcs.h"

extern "C" int FieldDialog_Destroy();

void Dialog_Destroy(void)
{
    FieldDialog_Destroy();
}
