#include "game/mob.h"
#include "game/vec.h"
#include "game/scroll_bar_funcs.h"
#include "game/mob_funcs.h"
#include "game/dungeon_menu_funcs.h"

struct Model;

struct LayoutData {
    int pad;
    Model *model;
};

struct Layout {
    LayoutData *data;
};

extern "C" char D_089BBAE8[1];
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
    char gap[0x1C];
    int mode;
    char gap2[0x14];
    int first;
    char gap3[0x1C];
    int second;
    char gap4[8];
    char label[4];

    void tint(LayoutColor c)
    {
        for (int i = 0; i < iconCount; i++) {
            Layout_SetPartAlpha(&layout, i, c);
        }
    }
};

extern "C" char D_089BBABC[1];

void DungeonMenu_Update(Card *card)
{
    DungeonMenu_UpdateOpen((DungeonMenu *)card);
    MenuIndicator_Update(&card->layout);
    int part;
    if ((part = Mob_FindPart((Script *)card->frame.data->model, D_089BBAE8)) != -1) {
        int row = 0;
        switch (card->mode) {
        case 1:
            row = card->first;
            break;
        case 2:
            row = card->second;
            break;
        }
        LayoutColor color = Mob_GetPartColor(card->frame.data->model, part);
        card->tint(color);
        Vec2A pos, at;
        Mob_GetPartPos((Script *)card->frame.data->model, part, &pos);
        at.x = pos.x;
        at.y = pos.y + 21 * row;
        card->pos = at;
    }
    Mob_Update((Mob *)card->frame.data);
    Mob_UpdateParts((MobLayout *)card->frame.data->model, 0, 0, 0);
    ScrollBar_Update((BarData *)card->label);
    part = Mob_FindPart((Script *)card->frame.data->model, D_089BBABC);
    if (part != -1) {
        Vec2A pos, at;
        LayoutColor labelColor = Mob_GetPartColor(card->frame.data->model, part);
        Mob_GetPartPos((Script *)card->frame.data->model, part, &pos);
        ScrollBar_SetAlpha((ScrollBar *)card->label, labelColor.rgba[3]);
        at.x = pos.x + 353.0f;
        at.y = pos.y + 1.0f;
        ScrollBar_SetPos(card->label, &at);
    }
}
