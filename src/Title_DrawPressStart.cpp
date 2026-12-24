#include "game/mob.h"
#include "game/title_screen.h"
#include "game/title_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Mob Mob;

typedef struct Scene {
    char pad00[4];
    Mob *mob;
} Scene;

extern const char s_list_add[1];
extern const char s_press[1];

void Title_DrawPressStart(Title *title)
{
    LayoutColor color;
    int frame = title->blinkFrame;
    float alpha;
    if (frame <= 20) {
        alpha = 1.0f - 0.4f * frame / 20.0f;
    } else {
        alpha = 0.4f * (frame - 20) / 20.0f + 0.6f;
    }
    {
        int part = Mob_FindPart((Script *)(((Scene *)title->mob)->mob), s_list_add);
        if (part) {
            color = Mob_GetPartColor((Script *)(((Scene *)title->mob)->mob), part);
            color.rgba[3] = (unsigned char)(int)(color.rgba[3] * alpha);
            Mob_SetPartColor((Script *)(((Scene *)title->mob)->mob), part, color);
        }
    }
    {
        int part = Mob_FindPart((Script *)(((Scene *)title->mob)->mob), s_press);
        if (part) {
            color = Mob_GetPartColor((Script *)(((Scene *)title->mob)->mob), part);
            color.rgba[3] = (unsigned char)(int)(color.rgba[3] * alpha);
            Mob_SetPartColor((Script *)(((Scene *)title->mob)->mob), part, color);
        }
    }
}
}
