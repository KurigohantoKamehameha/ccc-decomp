#include "game/layout.h"
#include "game/battle_hud.h"
struct LocalColor { unsigned char r, g, b, a; int V() const { return *(const int *)this; } };
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) { x = a; y = b; z = c; } };
struct __attribute__((aligned(16))) P2 { float x, y; P2() { x = 0; y = 0; } };

extern "C" {
extern const char D_089B1714[1], D_089B171C[1], D_089B1728[1], D_089B1734[1];
extern unsigned char g_BattleHelpVisible;
extern int g_BattleHelpMode;
void Layout_ReadPartPosColor(void *, int, V *, LocalColor *);
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, P2 *);
int Flag_Get(int);
void *Item_GetOwnedInCategory(int, int, int *);
void BattleHud_DrawItemRow(int, int, int, int, int, int, int, int, void *, int, bool, int, int, int);
void BattleHud_DrawItemList(BattleHud *s)
{
    V v(0, 0, 0);
    LocalColor c;
    Layout_ReadPartPosColor(&s->l60, 4, &v, &c);
    P2 a;
    Layout_GetPartPos(&s->l60, Layout_FindPart(&s->l60, D_089B1714), &a);
    P2 b;
    Layout_GetPartPos(&s->l60, Layout_FindPart(&s->l60, D_089B171C), &b);
    P2 d;
    Layout_GetPartPos(&s->l60, Layout_FindPart(&s->l60, D_089B1728), &d);
    P2 e;
    Layout_GetPartPos(&s->l60, Layout_FindPart(&s->l60, D_089B1734), &e);
    int top = s->f7F4[s->f7F8] - s->f7F4[s->f804];
    bool none = 1;
    for (int i = 0; i < 6; i++) {
        int count = 0;
        int col = c.a << 24 | 0xF0F0F0;
        if (s->f7F4[s->f804] == i)
            col = c.a << 24 | 0x48300D;
        if (Flag_Get(0x42))
            col = c.a << 24 | 0x969696;
        void *it = Item_GetOwnedInCategory((int)((unsigned)top + i), 0, &count);
        if (it) {
            BattleHud_DrawItemRow(a.x, a.y, b.x, b.y, d.x, d.y, e.x, e.y, it, i, s->f7F4[s->f804] == i, count, col, *(int *)&c);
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
