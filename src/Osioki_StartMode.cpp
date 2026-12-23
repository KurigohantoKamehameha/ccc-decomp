#include "game/layout.h"

struct Info { int a, b; unsigned char c, d; Info() {} Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d) {} };
struct S { char p[0x50]; char l0[0x60], l1[0x60], l2[0x60], l3[0x60], l4[0x60], l5[0x60], l6[0x60]; char q[0xC]; char seq[0x14]; Info info; int f31C, f320; char r[0x1C]; int f340; char t[0x5E0]; int f924, f928; };
extern "C" {
extern const char D_089B8D60[1];
extern const char *g_LayoutHidden;
void Layout_ShowPartNamed(void *, const char *, int); void Layout_SetFlags(void *, const char *); void Layout_ClearFlags(void *, const char *); void Layout_PlayMotion(void *, int, int, int);
void Osioki_SetPhase(void *, int); void Osioki_SetParam(void *, const Info *); int Osioki_IsValidMode(int); int Se_Play(int); void Osioki_PlayMotion12(S *); void Osioki_ShowOneChoice(S *); void Osioki_ShowTwoChoices(S *);
void Osioki_StartMode(S *s, int kind, int a, int b, int c)
{
    if (!Osioki_IsValidMode(kind)) return;
    Info info = s->info;
    if (!info.c) return;
    info.a = 0;
    info.c = 0;
    char *seq = s->seq;
    Osioki_SetParam(seq, &info);
    Osioki_SetPhase(seq, 0);
    s->f31C = kind;
    s->f320 = a;
    s->f340 = 0;
    s->f924 = b;
    s->f928 = c;
    switch (kind) {
    case 0: {
        Layout *l = (Layout *)s->l0;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 15, 0, 0);
        Layout_ShowPartNamed(s->l1, D_089B8D60, 0);
        Layout_PlayMotion(s->l5, 5, 0, 0);
        Se_Play(0x224);
        Osioki_PlayMotion12(s);
        break;
    }
    case 1:
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_PlayMotion(s->l5, 2, 0, 0);
        break;
    case 2:
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_PlayMotion(s->l5, 3, 0, 0);
        break;
    case 3:
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_PlayMotion(s->l5, 4, 0, 0);
        break;
    case 4:
        Osioki_ShowOneChoice(s);
        break;
    case 5: case 6: case 7: case 8: case 13: case 14:
        if (s->f320 == 0) Osioki_ShowTwoChoices(s);
        else Osioki_ShowOneChoice(s);
        break;
    case 9: {
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_SetFlags(s->l1, g_LayoutHidden);
        Layout_SetFlags(s->l2, g_LayoutHidden);
        Layout *l = (Layout *)s->l4;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 7, 0, 0);
        break;
    }
    case 10: {
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_SetFlags(s->l1, g_LayoutHidden);
        Layout_SetFlags(s->l2, g_LayoutHidden);
        Layout *l = (Layout *)s->l4;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 8, 0, 0);
        break;
    }
    case 11: {
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_SetFlags(s->l1, g_LayoutHidden);
        Layout_SetFlags(s->l2, g_LayoutHidden);
        Layout *l = (Layout *)s->l4;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 16, 0, 0);
        break;
    }
    case 12: {
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_SetFlags(s->l1, g_LayoutHidden);
        Layout_SetFlags(s->l2, g_LayoutHidden);
        Layout *l = (Layout *)s->l4;
        Layout_ClearFlags(l, g_LayoutHidden);
        Layout_PlayMotion(l, 9, 0, 0);
        break;
    }
    }
}
}
