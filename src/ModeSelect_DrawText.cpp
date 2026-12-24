#include "game/vec.h"
#include "game/layout.h"
#include "game/mob_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/chunk_funcs.h"
#include "game/text_funcs.h"
#include "game/layout_funcs.h"

extern "C" char s_font_00_3[1];

struct Card {
    char pad[0x48];
    Mob *frame;
    char pad4C[4];
    Layout layout;
    char chunk[0x1F4 - 0xB0];
    int textId;

    void tint(LayoutColor c)
    {
        for (int i = 0; i < layout.partCount; i++) {
            Layout_SetPartAlpha(&layout, i, c);
        }
    }
};

void ModeSelect_DrawText(ModeSelect *card)
{
    int part = Mob_FindPart(((Card *)card)->frame->layout, s_font_00_3);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(((Card *)card)->frame->layout, part);
    ((Card *)card)->tint(color);
    Vec2A pos;
    Mob_GetPartPos(((Card *)card)->frame->layout, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(x, y, 15, 0x12, (const char *)Chunk_Find(((Card *)card)->chunk, ((Card *)card)->textId), 0, color.word,
        scale, scale, 0, 0x200000, 0, 0xB, 0, 0);
}
