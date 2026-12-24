#include "game/number_funcs.h"
#include "game/number_globals.h"

struct Number {
    char data;
    ~Number();
};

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
