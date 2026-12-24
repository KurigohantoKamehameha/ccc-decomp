#include "game/layout.h"

struct Info { int a, b; unsigned char c, d; Info() {} Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d) {} };
struct Named { const char *name; int id; };
struct S { char p[0x50]; char l0[0x60], l1[0x60], l2[0x60], l3[0x60], l4[0x60], l5[0x60], l6[0x60]; char q[0xC]; char seq[0x10]; int f30C; Info info; };
extern "C" {
extern const char D_089B8B98[1], D_089B8D58[1], D_089B8D60[1], Osioki_UpdateMain_method[1];
extern const char *g_LayoutHidden;
void Layout_Setup(void *, int, int, int, int, int);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_SetFlags(void *, const char *);
void Layout_PlayMotion(void *, int, int, int);
void Osioki_SetPhase(void *, int);
int Layout_IsMotionStop(void *);
void Osioki_SetState(void *, const char *, int);
void Osioki_UpdateOpen(S *s)
{
    Info info = s->info;
    switch (s->f30C) {
    case 0:
        Layout_Setup(s->l0, 0x432, 0x433, 0x294, 0, 1);
        Layout_Setup(s->l1, 0x433, 0x433, 0x294, 0, 1);
        Layout_Setup(s->l2, 0x434, 0x433, 0x294, 0, 1);
        Layout_Setup(s->l3, 0x435, 0x433, 0x294, 0, 1);
        Layout_Setup(s->l4, 0x436, 0x433, 0x295, 0, 1);
        Layout_Setup(s->l5, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_Setup(s->l6, 0x437, 0x433, 0x294, 0, 1);
        Layout_ShowPartNamed(s->l6, D_089B8B98, 0);
        Named a[1] = { { D_089B8D58, 0x134000C } };
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(s->l4, a[i].name, a[i].id);
        Named b[1] = { { D_089B8D60, 0x134000C } };
        for (unsigned int i = 0; i < 1; i++)
            Layout_SetPartNamed(s->l3, b[i].name, b[i].id);
        Layout_SetFlags(s->l0, g_LayoutHidden);
        Layout_SetFlags(s->l1, g_LayoutHidden);
        Layout_SetFlags(s->l2, g_LayoutHidden);
        Layout_SetFlags(s->l4, g_LayoutHidden);
        Layout_SetFlags(s->l6, g_LayoutHidden);
        Layout_SetFlags(s->l3, g_LayoutHidden);
        Layout_PlayMotion(s->l3, 11, 0, 0);
        Layout_PlayMotion(s->l5, 5, 0, 0);
        Osioki_SetPhase(s->seq, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(s->l5))
            Osioki_SetState(s->seq, Osioki_UpdateMain_method, 0);
        break;
    }
}
}
