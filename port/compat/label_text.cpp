#include "label_text.h"

#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/gu.h"
#include "game/layout_funcs.h"
#include "game/palette.h"
#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/texture.h"

#include <string.h>

struct LabelLetter {
    short advance;
    unsigned char x, y, width;
};

#include "label_letters.h"

// The game has no pictures with this number.
static const int BANK = 0x3F0;
// Of a cell: the empty space at the left, the height, and the middle of the capitals
static const float SIDE = 2.0f;
static const float s_CellHeights[LABEL_SIZE_COUNT] = {14.0f, 12.0f, 18.0f};
static const float s_CellMiddles[LABEL_SIZE_COUNT] = {7.0f, 5.5f, 8.5f};

static const LabelLetter *Find(LabelSize size, char letter)
{
    const char *at = letter ? strchr(s_LetterList, letter) : 0;
    return at ? &s_Letters[size][at - s_LetterList] : 0;
}

bool LabelText_Has(char letter)
{
    return letter == ' ' || Find(LABEL_NORMAL, letter);
}

float LabelText_GetAdvance(LabelSize size, char letter)
{
    const LabelLetter *found = Find(size, letter == ' ' ? 'I' : letter);
    return found ? found->advance / 16.0f : 0.0f;
}

bool LabelText_Owns(const void *pixels)
{
    return pixels >= s_LetterPixels && pixels < s_LetterPixels + sizeof(s_LetterPixels);
}

static bool Prepare()
{
    static unsigned short colors[16] __attribute__((aligned(16)));
    static Palette palette;
    static TexImage image;
    static Texture texture = {1, 1, &image, &palette};
    TexBankEntry *entry = TexBank_Get(BANK);
    TexRef *picture;
    if (entry)
        return true;
    entry = (TexBankEntry *)TexBank_New(BANK, 1);
    if (!entry)
        return false;
    for (int i = 0; i < 16; i++)
        colors[i] = (unsigned short)(i << 12 | 0xFFF);
    palette.format = PALETTE_FORMAT_4444;
    palette.count = 16;
    palette.size = sizeof(colors);
    palette.colors = colors;
    image.format = GU_FORMAT_CLUT4;
    image.width = image.bufferWidth = (unsigned short)LETTERS_WIDTH;
    image.height = (unsigned short)LETTERS_HEIGHT;
    image.size = sizeof(s_LetterPixels);
    image.data = (void *)s_LetterPixels;
    picture = (TexRef *)entry->textures;
    picture->flags = TEX_REF_TEXTURE;
    picture->width = LETTERS_WIDTH;
    picture->height = LETTERS_HEIGHT;
    picture->texture = &texture;
    return true;
}

float LabelText_Draw(Layout *layout, float x, float y, LabelSize size, unsigned int color, const char *text, int count, float part, int priority)
{
    const int all = priority + Layout_GetPartPriority(layout, 0);
    const float top = y - s_CellMiddles[size];
    if (!Prepare())
        return x;
    for (int i = 0; i < count; i++) {
        const LabelLetter *letter = Find(size, text[i]);
        if (letter) {
            TexColorVertex corners[4];
            for (int k = 0; k < 4; k++) {
                corners[k].u = (float)(letter->x + k % 2 * letter->width);
                corners[k].v = (float)letter->y + (float)(k / 2) * s_CellHeights[size];
                corners[k].color = color;
                corners[k].x = x + ((float)(k % 2 * letter->width) - SIDE) * part;
                corners[k].y = top + (float)(k / 2) * s_CellHeights[size];
                corners[k].z = 0.0f;
            }
            Gfx_DrawPoly(corners, 0.0f, 0.0f, 0, 0, BANK << 16, Layout_GetLayer(layout), all);
        }
        x += LabelText_GetAdvance(size, text[i]) * part;
    }
    return x;
}
