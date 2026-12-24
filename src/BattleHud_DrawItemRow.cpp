#include "game/battle_digits.h"
extern "C" {
struct Item {
    char pad0[8];
    char name[0x5C];
    char desc[4];
};

extern unsigned char g_BattleHelpVisible;
extern int g_BattleHelpMode;
extern char g_BattleHelpText[1];
extern const char s_fmt_s_2[1];
int Text_Draw(float, float, int, int, const char *, int, unsigned, float, float, int, unsigned, int, int, int, int);
int sprintf(char *, const char *, ...);

void BattleHud_DrawItemRow(int iconX, int iconY, int nameX, int nameY, int numX, int numY, int markX, int markY,
    Item *item, int row, bool selected, int number, int color, int iconColor)
{
    int sprite = 0x1340006;
    BattleHud_DrawSprite(iconX, iconY + row * 21, 1.0f, 1.0f, 0.0f, iconColor, 0, 0, sprite, 0, 15, 1, 1);
    Text_Draw(nameX, nameY + row * 21 + 8, 15, 15, item->name, 0, color, 1.0f, 1.0f, 0, 0x200000, 0, 15, 0, 0);
    sprite = 0x1340044;
    BattleHud_DrawSprite(markX, markY + row * 21, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 15, 1, 1);
    for (int i = 0; i < 2; ++i) {
        if (i != 0 || number >= 10) {
            int digit;
            if (i == 0)
                digit = number / 10;
            else
                digit = number % 10;
            sprite = 0x1340016 + digit;
            BattleHud_DrawSprite(numX + i * 11, numY + row * 21, 1.0f, 1.0f, 0.0f, color, 0, 0, sprite, 0, 15, 1, 1);
        }
    }
    if (selected) {
        g_BattleHelpVisible = 1;
        char *buffer = g_BattleHelpText;
        g_BattleHelpMode = 2;
        sprintf(buffer, s_fmt_s_2, item->desc);
    }
}
}
