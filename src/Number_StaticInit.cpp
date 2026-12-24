#include "game/number_funcs.h"

extern "C" float g_DigitWidth;
extern "C" float g_DigitHeight;

void Number_StaticInit(void)
{
    g_DigitWidth = 6.0f;
    g_DigitHeight = 10.0f;
}
