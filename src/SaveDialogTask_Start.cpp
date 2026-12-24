#include "game/funcs.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void Pad_SetEnabled(void *, int, int);
extern M2C_UNK g_Pad;

void SaveDialogTask_Start(void *arg0)
{
    unsigned char new_var2;
    int new_var;
    new_var = 0;
    if (SaveDialog_Start((void *)(((s8 *)arg0) + 0x48)) != new_var) {
        *((s8 *)(((s8 *)arg0) + 0x690)) = 1;
        Pad_SetEnabled(&g_Pad, new_var2 = new_var, new_var);
    }
}
}
