#include "game/layout.h"
#include "game/battle_hud.h"
#include "game/types.h"
#include "game/vec_copy.h"
#include "game/battle_hud_funcs.h"
#include "game/flag_funcs.h"
#include "game/item_funcs.h"
#include "game/layout_funcs.h"
#include "game/selection_parts.h"

struct __attribute__((aligned(16))) P2 {
    float x, y;

    P2()
    {
        x = 0;
        y = 0;
    }
};

extern "C" {
extern const char s_icon[1], s_list_font[1], s_list_no_00[1], s_stock[1];
extern unsigned char g_BattleHelpVisible;
extern int g_BattleHelpMode;
void Layout_ReadPartPosColor(void *, int, Pos3W *, Color *);

void BattleHud_DrawItemList(BattleHud *hud)
{
    Pos3W v(0, 0, 0);
    Color c;
    Layout_ReadPartPosColor(&hud->supportLayout, 4, &v, &c);
    P2 a;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_icon), (Vec2 *)&a);
    P2 b;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_font), (Vec2 *)&b);
    P2 d;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_list_no_00), (Vec2 *)&d);
    P2 e;
    Layout_GetPartPos(&hud->supportLayout, Layout_FindPart(&hud->supportLayout, s_stock), (Vec2 *)&e);
    int top = hud->supportKind[hud->supportCursor] - hud->supportKind[hud->supportRow];
    bool none = 1;
    for (int i = 0; i < 6; i++) {
        int count = 0;
        int col = c.a << 24 | 0xF0F0F0;
        if (hud->supportKind[hud->supportRow] == i)
            col = c.a << 24 | 0x48300D;
        if (Flag_Get(0x42))
            col = c.a << 24 | 0x969696;
        void *it = Item_GetOwnedInCategory((int)((unsigned)top + i), 0, &count);
        if (it) {
            BattleHud_DrawItemRow(a.x, a.y, b.x, b.y, d.x, d.y, e.x, e.y, (Item *)it, i, hud->supportKind[hud->supportRow] == i,
                count, col, *(int *)&c);
            none = 0;
        }
    }
    if (none) {
        g_BattleHelpVisible = 1;
        g_BattleHelpMode = 0;
        g_BattleHelpMode |= 0x10;
    }
}
}
