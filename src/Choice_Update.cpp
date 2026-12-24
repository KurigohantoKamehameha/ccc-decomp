#include "game/mob.h"
#include "game/vec.h"
#include "game/render_task_funcs.h"
#include "game/mob_funcs.h"
#include "game/choice_funcs.h"

struct Model;

struct LayoutData {
    int pad;
    Model *model;
};

struct Layout {
    LayoutData *data;
};

extern "C" void *g_GameState;
extern "C" char D_089BCD18[1];
extern "C" void MenuIndicator_Update(Layout *);
extern "C" LayoutColor Mob_GetPartColor(Model *, int);
extern "C" void Layout_SetPartAlpha(Layout *, int, LayoutColor);

struct Card {
    char pad[0x48];
    Layout frame;
    char pad1[4];
    Layout layout;
    char pad2[0x74 - 0x54];
    int iconCount;
    char pad3[0x90 - 0x78];
    Vec2A pos;

    void tint(LayoutColor c)
    {
        for (int i = 0; i < iconCount; i++) {
            Layout_SetPartAlpha(&layout, i, c);
        }
    }
};

void Choice_Update(Card *card)
{
    Vec2A pos;
    Vec2A at;
    if (g_GameState) {
        return;
    }
    Choice_UpdateInput((Choice *)card);
    Mob_Update((Mob *)card->frame.data);
    RenderTask_UpdateAll((MobLayout *)card->frame.data->model);
    Mob_UpdateParts((MobLayout *)card->frame.data->model, 0, 0, 0);
    MenuIndicator_Update(&card->layout);
    int part = Mob_FindPart((Script *)card->frame.data->model, D_089BCD18);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(card->frame.data->model, part);
    card->tint(color);
    Mob_GetPartPos((Script *)card->frame.data->model, part, &pos);
    at.x = pos.x;
    at.y = pos.y;
    card->pos = at;
}
