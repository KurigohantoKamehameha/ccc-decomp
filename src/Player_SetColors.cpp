#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/player_funcs.h"
extern "C" char s_player[];

void Player_SetColors(int glassColor, int legColor)
{
    int result = (int)Actor_FindByName((const char *)(&s_player));
    if (result != 0) {
        Actor_SetColorIds((Actor *)result, glassColor, legColor);
    }
    g_Save.glassColor = glassColor;
    g_Save.legColor = legColor;
}
