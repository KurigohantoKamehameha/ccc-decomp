#include "game/save.h"
extern int func_088220EC(void);
int func_088337A4(void)
{
    int r = -1;
    int i = func_088220EC();
    if (i != -1) r = g_Save.servantVals[i];
    return r;
}
