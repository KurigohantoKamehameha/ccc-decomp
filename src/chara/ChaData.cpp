#include "game/cha_data_funcs.h"
#include "game/cha_data_globals.h"

char *ChaData_Text0(int index)
{
    if (index < 0 || index >= 0x212)
        return 0;
    char *text = g_ChaDataText;
    int count = index * 5;
    for (; count != 0; count--) {
        while (*text++) {
        }
    }
    return text;
}

char *ChaData_Text1(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    char **t = &g_ChaDataText;
    int n = i * 5 + 1;
    char *p = *t;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}

char *ChaData_Text2(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    char **t = &g_ChaDataText;
    int n = i * 5 + 2;
    char *p = *t;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}

char *ChaData_Text3(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    char **t = &g_ChaDataText;
    int n = i * 5 + 3;
    char *p = *t;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}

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
