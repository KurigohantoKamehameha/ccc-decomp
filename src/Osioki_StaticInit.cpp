#include "game/vec.h"
#include "game/osioki_funcs.h"
#include "game/text_globals.h"
#include "game/osioki_globals.h"

extern "C" struct Vec2 g_OsiokiTextSize;

void Osioki_StaticInit(void)
{
    g_OsiokiText.data = 0;
    g_OsiokiText.size = 0;
    g_OsiokiTextSize.x = g_DefaultTextSize;
    g_OsiokiTextSize.y = g_DefaultTextSize;
}
