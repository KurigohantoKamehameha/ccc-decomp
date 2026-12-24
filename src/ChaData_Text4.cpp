#include "game/cha_data_funcs.h"
#include "game/cha_data_globals.h"

char *ChaData_Text4(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    char **t = &g_ChaDataText;
    int n = i * 5 + 4;
    char *p = *t;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}
