#include "game/vec.h"
#include "game/layout.h"

typedef union {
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

extern "C" void ModeSelect_DrawText(Card *card)
{
    int part = Mob_FindPart(card->frame->layout, s_font_00_3);
    if (part == -1) {
        return;
    }
    Color color = Mob_GetPartColor(card->frame->layout, part);
    card->tint(color);
    Vec2A pos;
    Mob_GetPartPos(card->frame->layout, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(
        x, y, 15, 0x12, Chunk_Find(card->chunk, card->textId), 0, color.word, scale, scale, 0, 0x200000, 0, 0xB, 0, 0);
}
