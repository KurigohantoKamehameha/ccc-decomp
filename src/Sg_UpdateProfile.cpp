#include "game/layout.h"

extern "C" {
enum E4 { E40, E41 };
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Q { int a, b, c, d, e; unsigned char f, g, h; Uc i; };
struct Fl { unsigned char d, e; }; struct G { int a, b, c; Fl f; };
struct Pool { int f0[4]; int f10, f14; int f18[5], f2C[5]; };

struct Voc { char p[0x20]; int f20; }; struct Snd { int a; Voc f4; };
struct S { char p[0x50]; Layout l50, lB0, l110, l170, l1D0; char f230[0x10]; int state; Q q; char r[0x84]; char f2E0[0x30]; char f310[0xAC0]; char fDD0[0x800], f15D0[0x800], f1DD0[0x800], f25D0[0x1060]; int f3630[27]; int f369C; char t[0x40]; int f36E0; unsigned int f36E4; int f36E8, f36EC; };
extern const char D_089B9D20[1], D_089B9D28[1], D_089B9D30[1], D_089B999C[1], D_089B9D38[1], D_089B9B7C[1], D_089B9D40[1], Sg_UpdateClose_method[1], D_089B9D48[1], D_089B9B3C[1]; extern const char *g_LayoutHidden; extern Pool g_SgFiles; extern Snd *g_Sound; extern float g_DefaultTextSize;
extern unsigned int D_08A2E0A0, D_08A2E0C0, D_08A2E0E0, D_08A2E100; extern V D_08A2E0B0, D_08A2E0D0, D_08A2E0F0, D_08A2E110;
int Sg_GetSelectedEntry(S *); G SgEntry_Get(int); int Flag_Get(int); int func_088A46A4(int); void Layout_ShowPartNamed(Layout *, const char *, int); int Sg_GetSelectedUnlockedIndex(S *); int MenuInput_IsCrossPressed(int); int MenuInput_IsCirclePressed(int); void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char); void Sg_SetPhase(void *, int); void Se_Play(int); int TextField_CalcHeight(void *, int); void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int); void ScrollBar_SetPos(void *, V *); void func_0889CF2C(void *); void MenuInput_SelectUpDownWrap(int *, int, int); int Layout_IsMotionStop(Layout *); void Sg_SetState(void *, const char *, int); void Layout_Release(Layout *); void File_Free(int); void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); const char *Sg_GetCharaPakName(S *, int); void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...); void Pak_Release(char *); void Layout_SetFlags(Layout *, const char *); void Layout_ClearFlags(Layout *, const char *); void FadeRect_FadeIn(void *); void FadeRect_FadeOut(void *); void Sound_StopVoice(Snd *, int, int); int Sg_GetEntryText(S *, int, int); void Sg_PlayVoice(S *, int); void Sound_PlayVoice(Snd *, int, int, bool, int, int); void Sg_SetParam(void *, Q *); void SgEntry_Dtor(G *, int);
}
inline int Current(S *s) { int r = 9; Q *q = &s->q; int i = q->a; if (i >= 0 && i < s->f369C) r = s->f3630[i]; return r; }
inline void FreePool(Pool *p) { for (int i = 4; i >= 0; i--) { File_Free(p->f18[i]); p->f18[i] = 0; p->f2C[i] = 0; } if (p->f10) { File_Free(p->f10); p->f10 = 0; p->f14 = 0; } }
inline void Voice(Snd *p, int v, int a, bool b, int c, int d) { Sound_PlayVoice(p, v, a, b, c, d); }
inline void Help(Q &q, signed char n) { q.e = n; }
extern "C" void Sg_UpdateProfile(S *s)
{
    Q q = s->q;
    G g = SgEntry_Get(Sg_GetSelectedEntry(s));
    if (Flag_Get(0x71) && func_088A46A4(Current(s))) {
        g.f.d = 1;
        g.b = 3;
        g.f.e = 1;
    }
    Layout_ShowPartNamed(&s->l170, D_089B9D20, 1);
    Layout_ShowPartNamed(&s->l170, D_089B9D28, 1);
    Layout_ShowPartNamed(&s->l170, D_089B9D30, 1);
    Layout_ShowPartNamed(&s->l170, D_089B999C, 0);
    Layout_ShowPartNamed(&s->l170, D_089B9D38, 0);
    Layout_ShowPartNamed(&s->l170, D_089B9B7C, 0);
    if (g.f.d) {
        int lv = g.b;
        if (lv >= 3) {
            Layout_ShowPartNamed(&s->l170, D_089B999C, 1);
            Layout_ShowPartNamed(&s->l170, D_089B9D38, 1);
            Layout_ShowPartNamed(&s->l170, D_089B9B7C, 1);
            Layout_ShowPartNamed(&s->l170, D_089B9D30, 0);
            if (Sg_GetSelectedUnlockedIndex(s) == 7) Layout_ShowPartNamed(&s->l170, D_089B9D40, 0);
        }
        if (lv >= 2) Layout_ShowPartNamed(&s->l170, D_089B9D28, 0);
        if (lv > 0) Layout_ShowPartNamed(&s->l170, D_089B9D20, 0);
    }
    Layout *l;
    switch (s->state) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Layout_PlayMotion(&s->l170, 1, 1, 0);
            Sg_SetPhase(s->f230, 1);
        } else if (MenuInput_IsCirclePressed(-1)) {
            Se_Play(3);
            switch (q.b) {
            case 0:
                Sg_SetPhase(s->f230, 3);
                break;
            case 1: {
                if (!D_08A2E0A0) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    D_08A2E0A0 = 1;
                    D_08A2E0B0.x = w;
                    D_08A2E0B0.y = h;
                }
                int n = TextField_CalcHeight(s->fDD0, 0x1C);
                ScrollBar_SetupEx(s->f310, 177.0f, n * D_08A2E0B0.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(s->f310, &o);
                func_0889CF2C(s->f310);
                q.d = 0;
                Sg_SetPhase(s->f230, 8);
                break;
            }
            case 2: {
                if (!D_08A2E0C0) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    D_08A2E0C0 = 1;
                    D_08A2E0D0.x = w;
                    D_08A2E0D0.y = h;
                }
                int n = TextField_CalcHeight(s->f15D0, 0x1C);
                ScrollBar_SetupEx(s->f310, 177.0f, n * D_08A2E0D0.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(s->f310, &o);
                func_0889CF2C(s->f310);
                Sg_SetPhase(s->f230, 13);
                q.d = 0;
                break;
            }
            case 3: {
                if (!D_08A2E0E0) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    D_08A2E0E0 = 1;
                    D_08A2E0F0.x = w;
                    D_08A2E0F0.y = h;
                }
                int n = TextField_CalcHeight(s->f1DD0, 0x1C);
                ScrollBar_SetupEx(s->f310, 177.0f, n * D_08A2E0F0.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(s->f310, &o);
                func_0889CF2C(s->f310);
                Sg_SetPhase(s->f230, 18);
                q.d = 0;
                break;
            }
            case 4: {
                if (!D_08A2E100) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    D_08A2E100 = 1;
                    D_08A2E110.x = w;
                    D_08A2E110.y = h;
                }
                int n = TextField_CalcHeight(s->f25D0, 0x1C);
                ScrollBar_SetupEx(s->f310, 177.0f, n * D_08A2E110.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(s->f310, &o);
                func_0889CF2C(s->f310);
                Sg_SetPhase(s->f230, 23);
                q.d = 0;
                break;
            }
            }
        } else {
            int n = g.b;
            if (n > 0) {
                int u = Sg_GetSelectedUnlockedIndex(s);
                if (n == 3 && u == 8) n = 4;
                MenuInput_SelectUpDownWrap(&q.b, n, 0);
            }
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&s->l170)) {
            if (s->f36E4 == 1) {
                Sg_SetState(s->f230, Sg_UpdateClose_method, 0);
            } else {
                Layout_PlayMotion(&s->l50, 0, 1, 0);
                Sg_SetPhase(s->f230, 2);
            }
            Layout_Release(&s->l1D0);
            Layout_Release(&s->l170);
            FreePool(&g_SgFiles);
            TexBank_Free(0x265);
            ResTable_Remove(0x42C);
            LayoutRes_Unload(0x42C);
            const char *name = Sg_GetCharaPakName(s, Sg_GetSelectedUnlockedIndex(s));
            char buf[0x80];
            memset(buf, 0, 0x80);
            sprintf(buf, D_089B9D48, name, D_089B9B3C);
            Pak_Release(buf);
        }
        break;
    case 2:
        if (Layout_IsMotionStop(&s->l50)) {
            s->f36E0 = 0;
            Layout_SetFlags(&s->l1D0, g_LayoutHidden);
            Sg_SetPhase(s->f230, 0);
        }
        break;
    case 3:
        q.b = 0;
        q.c = 0;
        q.d = 0;
        q.e = -1;
        Layout_PlayMotion(&s->lB0, 0, 1, 0);
        Layout_ClearFlags(&s->lB0, g_LayoutHidden);
        FadeRect_FadeIn(s->f2E0);
        Sg_SetPhase(s->f230, 4);
        { Voc *v = &g_Sound->f4; s->f36EC = v->f20; }
        Sound_StopVoice(g_Sound, 0, 0x1E);
        break;
    case 4:
        if (Layout_IsMotionStop(&s->lB0)) Sg_SetPhase(s->f230, 5);
        break;
    case 5:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetPhase(s->f230, 6);
        } else if (MenuInput_IsCirclePressed(-1)) {
            int n = q.c;
            if (Sg_GetEntryText(s, n, 0)) Sg_PlayVoice(s, n);
            else Se_Play(7);
        } else {
            MenuInput_SelectUpDownWrap(&q.c, 10, 0);
        }
        break;
    case 6:
        Layout_PlayMotion(&s->lB0, 1, 1, 0);
        FadeRect_FadeOut(s->f2E0);
        Sg_SetPhase(s->f230, 7);
        break;
    case 7:
{
{ Layout *l = &s->lB0; int e = Layout_IsMotionStop(l); if (e) { Layout_SetFlags(l, g_LayoutHidden);
            Sg_SetPhase(s->f230, 0);
            int v = s->f36EC;
            if (v >= 0) Voice(g_Sound, v, 0, 1, 0x1E, 0x7F);
        }
}
        break;
    }
    case 8:
        Layout_PlayMotion(&s->l110, 0, 1, 0);
        Layout_ClearFlags(&s->l110, g_LayoutHidden);
        FadeRect_FadeIn(s->f2E0);
        q.e = 0;
        Sg_SetPhase(s->f230, 9);
        break;
    case 9:
        if (Layout_IsMotionStop(&s->l110)) Sg_SetPhase(s->f230, 10);
        break;
    case 10:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(s->f230, 11);
        break;
    case 11:
        Layout_PlayMotion(&s->l110, 1, 1, 0);
        FadeRect_FadeOut(s->f2E0);
        Sg_SetPhase(s->f230, 12);
        break;
    case 12:
        if (Layout_IsMotionStop(&s->l110)) {
            Layout_SetFlags(&s->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(s->f230, 0);
        }
        break;
    case 13:
        Layout_PlayMotion(&s->l110, 0, 1, 0);
        Layout_ClearFlags(&s->l110, g_LayoutHidden);
        FadeRect_FadeIn(s->f2E0);
        Help(q, 1);
        Sg_SetPhase(s->f230, 14);
        break;
    case 14:
        if (Layout_IsMotionStop(&s->l110)) Sg_SetPhase(s->f230, 15);
        break;
    case 15:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(s->f230, 16);
        break;
    case 16:
        Layout_PlayMotion(&s->l110, 1, 1, 0);
        FadeRect_FadeOut(s->f2E0);
        Sg_SetPhase(s->f230, 17);
        break;
    case 17:
        if (Layout_IsMotionStop(&s->l110)) {
            Layout_SetFlags(&s->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(s->f230, 0);
        }
        break;
    case 18:
        Layout_PlayMotion(&s->l110, 0, 1, 0);
        Layout_ClearFlags(&s->l110, g_LayoutHidden);
        FadeRect_FadeIn(s->f2E0);
        Help(q, 2);
        Sg_SetPhase(s->f230, 19);
        break;
    case 19:
        if (Layout_IsMotionStop(&s->l110)) Sg_SetPhase(s->f230, 20);
        break;
    case 20:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(s->f230, 21);
        break;
    case 21:
        Layout_PlayMotion(&s->l110, 1, 1, 0);
        FadeRect_FadeOut(s->f2E0);
        Sg_SetPhase(s->f230, 22);
        break;
    case 22:
        if (Layout_IsMotionStop(&s->l110)) {
            Layout_SetFlags(&s->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(s->f230, 0);
        }
        break;
    case 23:
        Layout_PlayMotion(&s->l110, 0, 1, 0);
        Layout_ClearFlags(&s->l110, g_LayoutHidden);
        FadeRect_FadeIn(s->f2E0);
        Help(q, 3);
        Sg_SetPhase(s->f230, 24);
        break;
    case 24:
        if (Layout_IsMotionStop(&s->l110)) Sg_SetPhase(s->f230, 25);
        break;
    case 25:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(s->f230, 26);
        break;
    case 26:
        Layout_PlayMotion(&s->l110, 1, 1, 0);
        FadeRect_FadeOut(s->f2E0);
        Sg_SetPhase(s->f230, 27);
        break;
    case 27:
        if (Layout_IsMotionStop(&s->l110)) {
            Layout_SetFlags(&s->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(s->f230, 0);
        }
        break;
    }
    Sg_SetParam(s->f230, &q);
    SgEntry_Dtor(&g, 2);
}
