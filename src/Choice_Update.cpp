#include "game/mob.h"
#include "game/vec.h"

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
extern "C" void Mob_Update(LayoutData *);
extern "C" void RenderTask_UpdateAll(Model *);
extern "C" void Mob_UpdateParts(Model *, int, int *, int *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" int Mob_FindPart(Model *, const char *);
extern "C" LayoutColor Mob_GetPartColor(Model *, int);
extern "C" void Mob_GetPartPos(Model *, int, Vec2A *);
extern "C" void Layout_SetPartAlpha(Layout *, int, LayoutColor);
struct Card;
extern "C" void Choice_UpdateInput(Card *);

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

extern "C" void Choice_Update(Card *card)
{
    Vec2A pos;
    Vec2A at;
    if (g_GameState) {
        return;
    }
    Choice_UpdateInput(card);
    Mob_Update(card->frame.data);
    RenderTask_UpdateAll(card->frame.data->model);
    Mob_UpdateParts(card->frame.data->model, 0, 0, 0);
    MenuIndicator_Update(&card->layout);
    int part = Mob_FindPart(card->frame.data->model, D_089BCD18);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(card->frame.data->model, part);
    card->tint(color);
    Mob_GetPartPos(card->frame.data->model, part, &pos);
    at.x = pos.x;
    at.y = pos.y;
    card->pos = at;
}
