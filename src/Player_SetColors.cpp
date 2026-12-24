#include "game/save.h"
struct S1 { char pad0[0x1C]; short f1C; short f1E; };
extern "C" char s_player[];
extern "C" int Actor_FindByName(void*);
extern "C" int Actor_SetColorIds(int, int, int);
extern "C" void Player_SetColors(int glassColor, int legColor)
{
    int result = Actor_FindByName((&s_player));
    if (result != 0) {
        Actor_SetColorIds(result, glassColor, legColor);
    }
    g_Save.glassColor = glassColor;
    g_Save.legColor = legColor;
}
