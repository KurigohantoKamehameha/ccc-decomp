#include "game/vec.h"
#include "game/layout.h"
struct ModeSelect;

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

extern "C" char s_font_00_3[1];
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
extern "C" int Mob_FindPart(struct Script *, const char *);
extern "C" Color Mob_GetPartColor(struct Script *, int);
extern "C" void Mob_GetPartPos(struct Script *, int, Vec2A *);
extern "C" const char *Chunk_Find(void *, int);
extern "C" void Text_Draw(
    float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);

struct Card {
    char pad[0x48];
    Mob *frame;
    char pad4C[4];
    Layout layout;
    char chunk[0x1F4 - 0xB0];
    int textId;

    void tint(Color c)
    {
        for (int i = 0; i < layout.partCount; i++) {
            Layout_SetPartAlpha(&layout, i, c);
        }
    }
};

extern "C" void ModeSelect_DrawText(ModeSelect *card)
{
    int part = Mob_FindPart(((Card *)card)->frame->layout, s_font_00_3);
    if (part == -1) {
        return;
    }
    Color color = Mob_GetPartColor(((Card *)card)->frame->layout, part);
    ((Card *)card)->tint(color);
    Vec2A pos;
    Mob_GetPartPos(((Card *)card)->frame->layout, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(
        x, y, 15, 0x12, Chunk_Find(((Card *)card)->chunk, ((Card *)card)->textId), 0, color.word, scale, scale, 0, 0x200000, 0, 0xB, 0, 0);
}
