#include "game/layout.h"

extern "C" {
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Info { int a, b, c, d, e; unsigned char f, g, h; Uc i; };
struct T { int w[0x40]; };
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };

struct S { char p[0x50]; char l50[0x60], lB0[0x60], l110[0x60], l170[0x60], l1D0[0x60]; char seq[0x10]; int state; Info info; char f25C[4]; Layout ind; char f2C0[0x32E0]; T t; char q[0x44]; int f36E4, f36E8, f36EC; char f36F0; };
extern int g_LayoutHidden; extern const char Sg_UpdateMain_method[1], Sg_Unload_method[1];
T SgList_Get(void); void SgList_Dtor(T *, int); void Layout_Setup(void *, int, int, int, unsigned char, unsigned char); void Layout_SetLayer(void *, int); void Layout_SetFlags(void *, int); void Layout_ClearFlags(void *, int); void Sg_SetupListParts(S *); void SgAsset_Request(void *, int, int); void MenuIndicator_Init(Layout *); void Layout_OverridePartColor(void *, int, Color); void Layout_SetAllPartOffsets(void *, V *); void Layout_SetPriority(void *, int); void Layout_PlayMotion(void *, int, unsigned char, unsigned char); void Sg_SetPhase(void *, int); const char *Sg_GetCharaPakName(S *, int); void Pak_Request(const char *, int, int, int, int); void Layout_SkipToEnd(void *); void Sg_SetParam(void *, Info *); int Layout_IsMotionStop(void *); void Sg_SetState(void *, const char *, int); int Pak_PendingCount(void); bool Sg_LoadChara(S *, int);
}
inline void Tint3(S *s, Layout *d, Color c) { for (int i = 0; i < s->ind.partCount; i++) Layout_OverridePartColor(d, i, c); }
extern "C" void Sg_UpdateOpen(S *s)
{
    Info info = s->info;
    if (!info.f) return;
    switch (s->state) {
    case 0: {
        T t = SgList_Get();
        V p;
        s->t = t;
        SgList_Dtor(&t, 2);
        Layout_Setup(s->l50, 0x429, 0x429, 0x258, 0, 1);
        Layout_SetLayer(s->l50, 2);
        Layout *m = (Layout *)s->lB0;
        Layout_Setup(m, 0x42A, 0x42A, 0x258, 0, 1);
        Layout_SetLayer(m, 1);
        Layout_SetFlags(m, g_LayoutHidden);
        m = (Layout *)s->l110;
        Layout_Setup(m, 0x42B, 0x42B, 0x258, 0, 1);
        Layout_SetLayer(m, 1);
        Layout_SetFlags(m, g_LayoutHidden);
        Sg_SetupListParts(s);
        Info c = s->info;
        int v = s->t.w[0x24 + c.a];
        SgAsset_Request(s->f2C0, c.a, v);
        MenuIndicator_Init(&s->ind);
        Color k;
        k.word = 0;
        Tint3(s, &s->ind, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&s->ind, &p);
        Layout_SetLayer(&s->ind, 2);
        Layout_SetPriority(&s->ind, 14);
        if (s->f36E4 == 0) {
            Layout_PlayMotion(s->l50, 0, 0, 0);
            Sg_SetPhase(s->seq, 1);
        } else {
            int id = s->f36E8;
            const char *name = Sg_GetCharaPakName(s, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(s->l50, 5, 1, 0);
                Layout_SkipToEnd(s->l50);
                Info b = s->info;
                b.a = id;
                Sg_SetParam(s->seq, &b);
                Sg_SetPhase(s->seq, 2);
            } else {
                Sg_SetPhase(s->seq, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop(s->l50)) Sg_SetState(s->seq, Sg_UpdateMain_method, 0);
        break;
    case 2:
        if (Layout_IsMotionStop(s->l50) && Pak_PendingCount() == 0) {
            if (Sg_LoadChara(s, s->f36E8)) {
                s->f36F0 = 0;
                Layout_SetFlags(s->l170, g_LayoutHidden);
                Sg_SetPhase(s->seq, 3);
            } else {
                Sg_SetPhase(s->seq, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(s->l170)) Sg_SetPhase(s->seq, 4);
        break;
    case 4:
        s->f36F0 = 1;
        Layout_ClearFlags(s->l170, g_LayoutHidden);
        Sg_SetState(s->seq, Sg_UpdateMain_method, 0);
        break;
    case 10:
        Sg_SetState(s->seq, Sg_Unload_method, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
