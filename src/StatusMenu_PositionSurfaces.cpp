#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V : Vec2WA { V() { x = 0.0f; y = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { Vec2WA pos; char p[0x10]; int color; char p2[0x10]; int f34; char q[0x18]; };
struct Ind : Layout { void Tint(Color c); };
struct S { char p[0x50]; char lay[0xAC0]; Surf a[10]; Surf b, c; char pad[0x50]; Ind ind; char q[0x30]; int fFB0, fFB4; };
extern const char *D_08A29150, *D_08A29154, *D_08A29158, *D_08A2915C, *D_08A290E4; extern int D_089BB8A4; extern float D_08B64FA0;
int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, V *); Color Layout_GetPartColorNamed(Layout *, const char *); void Layout_ShowPartNamed(Layout *, const char *, int); void Layout_SetPartAlpha(Layout *, int, Color);
void func_089986A8(Vec2WA *, Vec2WA *, Vec2WA *); void Layout_SetAllPartOffsets(Layout *, V *); void MenuIndicator_Update(void *);
inline void Ind::Tint(Color c) { for (int i = 0; i < partCount; i++) Layout_SetPartAlpha(this, i, c); }
inline Vec2WA Add(Vec2WA &a, Vec2WA &b) { Vec2WA r; func_089986A8(&r, &a, &b); return r; }
inline void Alpha(Surf *s, int c) { int k = s->color; s->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF); s->f34 |= D_089BB8A4; }
inline void Alpha3(Surf *s, int c) { s->f34 |= D_089BB8A4; s->color = (((c >> 24) & 0xFF) << 24) | (((s->color >> 16) & 0xFF) << 16) | (((s->color >> 8) & 0xFF) << 8) | (s->color & 0xFF); }
void StatusMenu_PositionSurfaces(S *s)
{
    Layout *l = (Layout *)s->lay;
    V a;
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A29150), &a);
    Color c = Layout_GetPartColorNamed(l, D_08A29150);
    for (int i = 0; i < 10; i++)
        Alpha(&s->a[i], c.word);
    Alpha3(&s->b, c.word);
    Alpha3(&s->c, c.word);
    Vec2WA p;
    p.x = a.x + 36.0f + D_08B64FA0;
    p.y = a.y + 129.0f;
    V q;
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A29154), &q);
    bool last = s->fFB4 == 5;
    V r;
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A290E4), &r);
    if (!last) {
        Vec2WA off;
        float x = s->fFB0, y = s->fFB4;
        off.x = x * 217.0f;
        off.y = y * 21.0f;
        (Vec2WA &)r = Add(r, off);
        Layout_ShowPartNamed(l, D_08A29158, 1);
        Layout_ShowPartNamed(l, D_08A2915C, 0);
    } else {
        r.y = p.y;
        Layout_ShowPartNamed(l, D_08A29158, 0);
        Layout_ShowPartNamed(l, D_08A2915C, 1);
    }
    Layout_SetAllPartOffsets(&s->ind, &r);
    MenuIndicator_Update(&s->ind);
    s->ind.Tint(c);
}
}
