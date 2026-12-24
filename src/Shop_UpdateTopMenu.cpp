#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } V(int n) { x = 0.0f; y = n * 21.0f; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char name[0x30]; unsigned char a, b, c, d; Uc e; };
struct S { char p[0xB0]; char fade[0x190]; char lay[0x60]; char l2A0[0xA10]; char seq[0x10]; int state; Req req; char q[0x9C]; const char *cursorPart; };
extern const char *g_ShopShopCgr02Part, *g_ShopSharCsr00Part; extern int g_LayoutHidden; extern const char Shop_UpdateCategoryMenu_method[1], s_shar_32x32_00_6[1];
void Layout_SetPartNamed(void *, const char *, int); void Layout_ClearFlags(void *, int); void Layout_SetFlags(void *, int); void Layout_ResetParts(void *); bool Shop_IsPrevState(void *, const char *); void Layout_PlayMotion(void *, int, int, int); void Shop_SetPhase(void *, int); void FadeRect_FadeIn(void *); void FadeRect_FadeOut(void *); void Shop_SetParam(void *, const Req *); void Layout_SetPartOffsetNamed(void *, const char *, V *); int Layout_GetFrame(void *); void Shop_SelectNext(S *); void Shop_SelectPrev(S *); int Layout_IsMotionStop(void *); int MenuInput_SelectUpDownWrap(int *, int, int); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); void Shop_PlayCategoryVoice(S *); void Shop_SetState(void *, const char *, int);
}
inline void Leave(S *s)
{
    Shop_SetPhase(s->seq, 3);
    Layout_PlayMotion(s->lay, 8, 1, 0);
    Shop_SelectNext(s);
}
extern "C" void Shop_UpdateTopMenu(S *s)
{
    switch (s->state) {
    case 0:
        Layout_SetPartNamed(s->lay, g_ShopShopCgr02Part, 0x130001C);
        Layout_ClearFlags(s->lay, g_LayoutHidden);
        Layout_SetFlags(s->l2A0, g_LayoutHidden);
        Layout_ResetParts(s->lay);
        Req r = s->req;
        if (Shop_IsPrevState(s->seq, Shop_UpdateCategoryMenu_method)) {
            Layout_PlayMotion(s->lay, 3, 1, 0);
            Shop_SetPhase(s->seq, 1);
        } else {
            Layout_ClearFlags(s->lay, g_LayoutHidden);
            Layout_PlayMotion(s->lay, 0, 1, 0);
            r.v0 = 0;
            r.v1 = 0;
            r.a = 0;
            Shop_SetPhase(s->seq, 1);
            FadeRect_FadeIn(s->fade);
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v0 * 21.0f);
        Layout_SetPartOffsetNamed(s->lay, s_shar_32x32_00_6, &p);
        s->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(s->lay, s->cursorPart, &p);
        break;
    case 1:
        if (Layout_GetFrame(s->lay) == 11)
            Shop_SelectNext(s);
        if (Layout_IsMotionStop(s->lay))
            Shop_SetPhase(s->seq, 2);
        break;
    case 2:
        {
            Req r = s->req;
            int cur = r.v0;
            int k = MenuInput_SelectUpDownWrap(&cur, 2, 0);
            if (k == 1) {
                Shop_SelectPrev(s);
                r.v0 = cur;
                Layout_PlayMotion(s->lay, 5, 1, 0);
            } else if (k == 2) {
                Shop_SelectNext(s);
                r.v0 = cur;
                Layout_PlayMotion(s->lay, 4, 1, 0);
            }
            V p(0.0f, cur * 21.0f);
            Layout_SetPartOffsetNamed(s->lay, s_shar_32x32_00_6, &p);
            Layout_SetPartOffsetNamed(s->lay, s->cursorPart, &p);
            bool ok = false, back = false;
            if (MenuInput_IsCirclePressed(3)) {
                ok = true;
            } else if (MenuInput_IsCrossPressed(1)) {
                back = true;
                r.d = 1;
            }
            Shop_SetParam(s->seq, &r);
            bool voice = false;
            if (back == true) {
                Leave(s);
                FadeRect_FadeOut(s->fade);
                voice = true;
            } else if (ok == true) {
                switch (r.v0) {
                case 0:
                    Leave(s);
                    break;
                case 1:
                    Leave(s);
                    break;
                default:
                    Leave(s);
                    FadeRect_FadeOut(s->fade);
                    voice = true;
                    break;
                }
            }
            if (voice)
                Shop_PlayCategoryVoice(s);
            break;
        }
    case 3:
        if (Layout_IsMotionStop(s->lay))
            Shop_SetPhase(s->seq, 4);
        break;
    case 4:
        {
            Req r = s->req;
            if (r.d == 1) {
                r.b = 1;
                r.d = 0;
            } else {
                switch (r.v0) {
                case 0:
                case 1:
                    Shop_SetState(s->seq, Shop_UpdateCategoryMenu_method, 0);
                    break;
                default:
                    r.b = 1;
                    break;
                }
            }
            Shop_SetParam(s->seq, &r);
            break;
        }
    }
}
