#include "game/number_funcs.h"

struct Number {
    char data;
    ~Number();
};

extern "C" Number *g_Number;

inline Number *Number_Get(void)
{
    if (g_Number)
        return g_Number;
    return 0;
}

void Number_Delete(void)
{
    if (g_Number) {
        delete Number_Get();
        g_Number = 0;
    }
}
