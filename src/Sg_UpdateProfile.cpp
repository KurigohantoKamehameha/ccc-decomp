#include "game/layout.h"

extern "C" {
enum E4 { E40, E41 };
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Q { int a, b, c, d, e; unsigned char f, g, h; Uc i; };
struct Fl { unsigned char d, e; }; struct G { int a, b, c; Fl f; };
struct Pool { int f0[4]; int f10, f14; int f18[5], f2C[5]; };

struct Voc { char p[0x20]; int f20; }; struct Snd { int a; Voc f4; };
struct S { char p[0x50]; Layout l50, lB0, l110, l170, l1D0; char f230[0x10]; int state; Q q; char r[0x84]; char f2E0[0x30]; char f310[0xAC0]; char fDD0[0x800], f15D0[0x800], f1DD0[0x800], f25D0[0x1060]; int entryIds[27]; int entryCount; char t[0x40]; int f36E0; unsigned int openMode; int f36E8, f36EC; };
extern const char s_sg01_b[1], s_sg02_b[1], s_sg03_b[1], s_sg04_a[1], s_sg04_b[1], s_point4[1], s_help[1], Sg_UpdateClose_method[1], s_fmt_s_s_3[1], s_pak_2[1]; extern const char *g_LayoutHidden; extern Pool g_SgFiles; extern Snd *g_Sound; extern float g_DefaultTextSize;
extern unsigned int D_08A2E0A0, D_08A2E0C0, D_08A2E0E0, D_08A2E100; extern V D_08A2E0B0, D_08A2E0D0, D_08A2E0F0, D_08A2E110;
int Sg_GetSelectedEntry(S *); G SgEntry_Get(int); int Flag_Get(int); int SgEntry_IsUnlockedByFlag71(int); void Layout_ShowPartNamed(Layout *, const char *, int); int Sg_GetSelectedUnlockedIndex(S *); int MenuInput_IsCrossPressed(int); int MenuInput_IsCirclePressed(int); void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char); void Sg_SetPhase(void *, int); void Se_Play(int); int TextField_CalcHeight(void *, int); void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int); void ScrollBar_SetPos(void *, V *); void ScrollBar_SetAdditive(void *); void MenuInput_SelectUpDownWrap(int *, int, int); int Layout_IsMotionStop(Layout *); void Sg_SetState(void *, const char *, int); void Layout_Release(Layout *); void File_Free(int); void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); const char *Sg_GetCharaPakName(S *, int); void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...); void Pak_Release(char *); void Layout_SetFlags(Layout *, const char *); void Layout_ClearFlags(Layout *, const char *); void FadeRect_FadeIn(void *); void FadeRect_FadeOut(void *); void Sound_StopVoice(Snd *, int, int); int Sg_GetEntryText(S *, int, int); void Sg_PlayVoice(S *, int); void Sound_PlayVoice(Snd *, int, int, bool, int, int); void Sg_SetParam(void *, Q *); void SgEntry_Dtor(G *, int);
}
inline int Current(S *s) { int r = 9; Q *q = &s->q; int i = q->a; if (i >= 0 && i < s->entryCount) r = s->entryIds[i]; return r; }
inline void FreePool(Pool *p) { for (int i = 4; i >= 0; i--) { File_Free(p->f18[i]); p->f18[i] = 0; p->f2C[i] = 0; } if (p->f10) { File_Free(p->f10); p->f10 = 0; p->f14 = 0; } }
inline void Voice(Snd *p, int v, int a, bool b, int c, int d) { Sound_PlayVoice(p, v, a, b, c, d); }
inline void Help(Q &q, signed char n) { q.e = n; }
extern "C" void Sg_UpdateProfile(S *sg)
{
    Q q = sg->q;
    G g = SgEntry_Get(Sg_GetSelectedEntry(sg));
    if (Flag_Get(0x71) && SgEntry_IsUnlockedByFlag71(Current(sg))) {
        g.f.d = 1;
        g.b = 3;
        g.f.e = 1;
    }
    Layout_ShowPartNamed(&sg->l170, s_sg01_b, 1);
    Layout_ShowPartNamed(&sg->l170, s_sg02_b, 1);
    Layout_ShowPartNamed(&sg->l170, s_sg03_b, 1);
    Layout_ShowPartNamed(&sg->l170, s_sg04_a, 0);
    Layout_ShowPartNamed(&sg->l170, s_sg04_b, 0);
    Layout_ShowPartNamed(&sg->l170, s_point4, 0);
    if (g.f.d) {
        int lv = g.b;
        if (lv >= 3) {
            Layout_ShowPartNamed(&sg->l170, s_sg04_a, 1);
            Layout_ShowPartNamed(&sg->l170, s_sg04_b, 1);
            Layout_ShowPartNamed(&sg->l170, s_point4, 1);
            Layout_ShowPartNamed(&sg->l170, s_sg03_b, 0);
            if (Sg_GetSelectedUnlockedIndex(sg) == 7) Layout_ShowPartNamed(&sg->l170, s_help, 0);
        }
        if (lv >= 2) Layout_ShowPartNamed(&sg->l170, s_sg02_b, 0);
        if (lv > 0) Layout_ShowPartNamed(&sg->l170, s_sg01_b, 0);
    }
    Layout *l;
    switch (sg->state) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Layout_PlayMotion(&sg->l170, 1, 1, 0);
            Sg_SetPhase(sg->f230, 1);
        } else if (MenuInput_IsCirclePressed(-1)) {
            Se_Play(3);
            switch (q.b) {
            case 0:
                Sg_SetPhase(sg->f230, 3);
                break;
            case 1: {
                if (!D_08A2E0A0) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    D_08A2E0A0 = 1;
                    D_08A2E0B0.x = w;
                    D_08A2E0B0.y = h;
                }
                int n = TextField_CalcHeight(sg->fDD0, 0x1C);
                ScrollBar_SetupEx(sg->f310, 177.0f, n * D_08A2E0B0.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(sg->f310, &o);
                ScrollBar_SetAdditive(sg->f310);
                q.d = 0;
                Sg_SetPhase(sg->f230, 8);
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
                int n = TextField_CalcHeight(sg->f15D0, 0x1C);
                ScrollBar_SetupEx(sg->f310, 177.0f, n * D_08A2E0D0.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(sg->f310, &o);
                ScrollBar_SetAdditive(sg->f310);
                Sg_SetPhase(sg->f230, 13);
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
                int n = TextField_CalcHeight(sg->f1DD0, 0x1C);
                ScrollBar_SetupEx(sg->f310, 177.0f, n * D_08A2E0F0.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(sg->f310, &o);
                ScrollBar_SetAdditive(sg->f310);
                Sg_SetPhase(sg->f230, 18);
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
                int n = TextField_CalcHeight(sg->f25D0, 0x1C);
                ScrollBar_SetupEx(sg->f310, 177.0f, n * D_08A2E110.y, 0xFFBEB450, 0xFF323232, n - 7, 1, 8);
                V o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos(sg->f310, &o);
                ScrollBar_SetAdditive(sg->f310);
                Sg_SetPhase(sg->f230, 23);
                q.d = 0;
                break;
            }
            }
        } else {
            int n = g.b;
            if (n > 0) {
                int u = Sg_GetSelectedUnlockedIndex(sg);
                if (n == 3 && u == 8) n = 4;
                MenuInput_SelectUpDownWrap(&q.b, n, 0);
            }
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&sg->l170)) {
            if (sg->openMode == 1) {
                Sg_SetState(sg->f230, Sg_UpdateClose_method, 0);
            } else {
                Layout_PlayMotion(&sg->l50, 0, 1, 0);
                Sg_SetPhase(sg->f230, 2);
            }
            Layout_Release(&sg->l1D0);
            Layout_Release(&sg->l170);
            FreePool(&g_SgFiles);
            TexBank_Free(0x265);
            ResTable_Remove(0x42C);
            LayoutRes_Unload(0x42C);
            const char *name = Sg_GetCharaPakName(sg, Sg_GetSelectedUnlockedIndex(sg));
            char buf[0x80];
            memset(buf, 0, 0x80);
            sprintf(buf, s_fmt_s_s_3, name, s_pak_2);
            Pak_Release(buf);
        }
        break;
    case 2:
        if (Layout_IsMotionStop(&sg->l50)) {
            sg->f36E0 = 0;
            Layout_SetFlags(&sg->l1D0, g_LayoutHidden);
            Sg_SetPhase(sg->f230, 0);
        }
        break;
    case 3:
        q.b = 0;
        q.c = 0;
        q.d = 0;
        q.e = -1;
        Layout_PlayMotion(&sg->lB0, 0, 1, 0);
        Layout_ClearFlags(&sg->lB0, g_LayoutHidden);
        FadeRect_FadeIn(sg->f2E0);
        Sg_SetPhase(sg->f230, 4);
        { Voc *v = &g_Sound->f4; sg->f36EC = v->f20; }
        Sound_StopVoice(g_Sound, 0, 0x1E);
        break;
    case 4:
        if (Layout_IsMotionStop(&sg->lB0)) Sg_SetPhase(sg->f230, 5);
        break;
    case 5:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetPhase(sg->f230, 6);
        } else if (MenuInput_IsCirclePressed(-1)) {
            int n = q.c;
            if (Sg_GetEntryText(sg, n, 0)) Sg_PlayVoice(sg, n);
            else Se_Play(7);
        } else {
            MenuInput_SelectUpDownWrap(&q.c, 10, 0);
        }
        break;
    case 6:
        Layout_PlayMotion(&sg->lB0, 1, 1, 0);
        FadeRect_FadeOut(sg->f2E0);
        Sg_SetPhase(sg->f230, 7);
        break;
    case 7:
{
{ Layout *l = &sg->lB0; int e = Layout_IsMotionStop(l); if (e) { Layout_SetFlags(l, g_LayoutHidden);
            Sg_SetPhase(sg->f230, 0);
            int v = sg->f36EC;
            if (v >= 0) Voice(g_Sound, v, 0, 1, 0x1E, 0x7F);
        }
}
        break;
    }
    case 8:
        Layout_PlayMotion(&sg->l110, 0, 1, 0);
        Layout_ClearFlags(&sg->l110, g_LayoutHidden);
        FadeRect_FadeIn(sg->f2E0);
        q.e = 0;
        Sg_SetPhase(sg->f230, 9);
        break;
    case 9:
        if (Layout_IsMotionStop(&sg->l110)) Sg_SetPhase(sg->f230, 10);
        break;
    case 10:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(sg->f230, 11);
        break;
    case 11:
        Layout_PlayMotion(&sg->l110, 1, 1, 0);
        FadeRect_FadeOut(sg->f2E0);
        Sg_SetPhase(sg->f230, 12);
        break;
    case 12:
        if (Layout_IsMotionStop(&sg->l110)) {
            Layout_SetFlags(&sg->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(sg->f230, 0);
        }
        break;
    case 13:
        Layout_PlayMotion(&sg->l110, 0, 1, 0);
        Layout_ClearFlags(&sg->l110, g_LayoutHidden);
        FadeRect_FadeIn(sg->f2E0);
        Help(q, 1);
        Sg_SetPhase(sg->f230, 14);
        break;
    case 14:
        if (Layout_IsMotionStop(&sg->l110)) Sg_SetPhase(sg->f230, 15);
        break;
    case 15:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(sg->f230, 16);
        break;
    case 16:
        Layout_PlayMotion(&sg->l110, 1, 1, 0);
        FadeRect_FadeOut(sg->f2E0);
        Sg_SetPhase(sg->f230, 17);
        break;
    case 17:
        if (Layout_IsMotionStop(&sg->l110)) {
            Layout_SetFlags(&sg->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(sg->f230, 0);
        }
        break;
    case 18:
        Layout_PlayMotion(&sg->l110, 0, 1, 0);
        Layout_ClearFlags(&sg->l110, g_LayoutHidden);
        FadeRect_FadeIn(sg->f2E0);
        Help(q, 2);
        Sg_SetPhase(sg->f230, 19);
        break;
    case 19:
        if (Layout_IsMotionStop(&sg->l110)) Sg_SetPhase(sg->f230, 20);
        break;
    case 20:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(sg->f230, 21);
        break;
    case 21:
        Layout_PlayMotion(&sg->l110, 1, 1, 0);
        FadeRect_FadeOut(sg->f2E0);
        Sg_SetPhase(sg->f230, 22);
        break;
    case 22:
        if (Layout_IsMotionStop(&sg->l110)) {
            Layout_SetFlags(&sg->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(sg->f230, 0);
        }
        break;
    case 23:
        Layout_PlayMotion(&sg->l110, 0, 1, 0);
        Layout_ClearFlags(&sg->l110, g_LayoutHidden);
        FadeRect_FadeIn(sg->f2E0);
        Help(q, 3);
        Sg_SetPhase(sg->f230, 24);
        break;
    case 24:
        if (Layout_IsMotionStop(&sg->l110)) Sg_SetPhase(sg->f230, 25);
        break;
    case 25:
        if (MenuInput_IsCrossPressed(1)) Sg_SetPhase(sg->f230, 26);
        break;
    case 26:
        Layout_PlayMotion(&sg->l110, 1, 1, 0);
        FadeRect_FadeOut(sg->f2E0);
        Sg_SetPhase(sg->f230, 27);
        break;
    case 27:
        if (Layout_IsMotionStop(&sg->l110)) {
            Layout_SetFlags(&sg->l110, g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase(sg->f230, 0);
        }
        break;
    }
    Sg_SetParam(sg->f230, &q);
    SgEntry_Dtor(&g, 2);
}
