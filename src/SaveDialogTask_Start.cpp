#include "game/funcs.h"
extern "C" {

void Pad_SetEnabled(void *, int, int);
extern int g_Pad;

void SaveDialogTask_Start(void *arg0)
{
    unsigned char new_var2;
    int new_var;
    new_var = 0;
    if (SaveDialog_Start((void *)(((signed char *)arg0) + 0x48)) != new_var) {
        *((signed char *)(((signed char *)arg0) + 0x690)) = 1;
        Pad_SetEnabled(&g_Pad, new_var2 = new_var, new_var);
    }
}
}
