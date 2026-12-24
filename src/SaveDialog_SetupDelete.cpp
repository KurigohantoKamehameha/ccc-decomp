#include "game/save_dialog_funcs.h"

struct S1;

struct S1 {
    char pad0[0x30];
    int mode;
};

void SaveDialog_SetupDelete(SaveDialog *saveDialog, void *p1Arg)
{
    int p0 = (int)saveDialog;
    S1 *p1 = (S1 *)p1Arg;
    p1->mode = 0x7;
}
