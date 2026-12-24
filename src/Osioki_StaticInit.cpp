#include "game/vec.h"
#include "game/osioki_funcs.h"

struct P {
    int a, b;
};
extern "C" struct P g_OsiokiText;
extern "C" struct Vec2 g_OsiokiTextSize;
extern "C" float g_DefaultTextSize;

void Osioki_StaticInit(void)
{
    g_OsiokiText.a = 0;
    g_OsiokiText.b = 0;
    g_OsiokiTextSize.x = g_DefaultTextSize;
    g_OsiokiTextSize.y = g_DefaultTextSize;
}
