#include "game/cha_data_funcs.h"

extern "C" {
extern char *g_ChaDataText;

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
}
