#include "game/vec.h"
#include "game/layout.h"

struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct St { int mode, a0, a1, a2, a3, a4, count, b0, b1, b2; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct S { char p[0x210]; char f210[0xC], f21C[0x24]; char f240[0x60], lay[0xA10]; char seq[0x14]; St st; char q[0xC]; char bar[0x90]; const char *fDC0; char q2[0x12]; unsigned char fDD6, fDD7; };
extern "C" {
extern const char *g_LayoutHidden, *D_08A28FA8, *D_08A28FAC, *D_08A28F70, *D_08A28F88, *D_08A28F8C;
void Layout_SetFlags(void *, const char *);
void Layout_ClearFlags(void *, const char *);
void Layout_PlayMotion(void *, int, bool, int);
void ListCursor_Reset(void *);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_SetPartOffsetNamed(void *, const char *, Vec2A *);
int Shop_CountOwnedEquips(S *);
int Equip_CountOwnedAll(void);
void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int);
void Shop_SetParam(void *, St *);
}
inline void SetBar(S *s, int n) { ScrollBar_SetupEx(s->bar, 133.0f, n * 19.0f, 0xFF92C928, 0xFF293E00, n, 1, 14); }
extern "C" void Shop_SetupEquipList(S *s, int motion)
{
    s->fDD7 = 0;
    Layout_SetFlags(s->f240, g_LayoutHidden);
    Layout_ClearFlags(s->lay, g_LayoutHidden);
    Layout_PlayMotion(s->lay, motion, 1, 0);
    int a = 0x130002D, b = 0x130001D;
    St st = s->st;
    ListCursor_Reset(s->f21C);
    st.a3 = 0;
    st.a4 = 0;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(s->lay, D_08A28FA8, a);
    Layout_SetPartNamed(s->lay, D_08A28FAC, b);
    Vec2A p;
    p.y = st.a4 * 19.0f;
    p.x = 0;
    Vec2A *w = &p;
    Layout_SetPartOffsetNamed(s->lay, D_08A28F70, w);
    s->fDC0 = D_08A28F88;
    Layout_SetPartOffsetNamed(s->lay, D_08A28F88, &p);
    if (*(int *)&st == 0) {
        SetBar(s, Shop_CountOwnedEquips(s));
        Layout_SetPartNamed(s->lay, D_08A28F8C, 0x1300027);
    } else if (*(int *)&st == 1) {
        SetBar(s, Equip_CountOwnedAll());
        Layout_SetPartNamed(s->lay, D_08A28F8C, 0x130002A);
    }
    Shop_SetParam(s->seq, &st);
}
