#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/shop.h"
extern "C" {
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };


extern const char *g_ShopShopCgr02Part, *g_ShopSharCsr00Part; extern int g_LayoutHidden; extern const char Shop_UpdateCategoryMenu_method[1], s_shar_32x32_00_6[1];
void Layout_SetPartNamed(void *, const char *, int); void Layout_ClearFlags(void *, int); void Layout_SetFlags(void *, int); void Layout_ResetParts(void *); bool Shop_IsPrevState(void *, const char *); void Layout_PlayMotion(void *, int, int, int); void Shop_SetPhase(void *, int); void FadeRect_FadeIn(void *); void FadeRect_FadeOut(void *); void Shop_SetParam(void *, const ShopParams *); void Layout_SetPartOffsetNamed(void *, const char *, Pos2 *); int Layout_GetFrame(void *); void Shop_SelectNext(Shop *); void Shop_SelectPrev(Shop *); int Layout_IsMotionStop(void *); int MenuInput_SelectUpDownWrap(int *, int, int); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); void Shop_PlayCategoryVoice(Shop *); void Shop_SetState(void *, const char *, int);
}
inline void Leave(Shop *s)
{
    Shop_SetPhase(&s->state, 3);
    Layout_PlayMotion(&s->layout, 8, 1, 0);
    Shop_SelectNext(s);
}
extern "C" void Shop_UpdateTopMenu(Shop *s)
{
    switch (s->state.phase) {
    case 0:
        Layout_SetPartNamed(&s->layout, g_ShopShopCgr02Part, 0x130001C);
        Layout_ClearFlags(&s->layout, g_LayoutHidden);
        Layout_SetFlags(&s->listLayout, g_LayoutHidden);
        Layout_ResetParts(&s->layout);
        ShopParams r = s->params;
        if (Shop_IsPrevState(&s->state, Shop_UpdateCategoryMenu_method)) {
            Layout_PlayMotion(&s->layout, 3, 1, 0);
            Shop_SetPhase(&s->state, 1);
        } else {
            Layout_ClearFlags(&s->layout, g_LayoutHidden);
            Layout_PlayMotion(&s->layout, 0, 1, 0);
            r.selling = 0;
            r.menuRow = 0;
            r.f58 = 0;
            Shop_SetPhase(&s->state, 1);
            FadeRect_FadeIn(&s->fade);
        }
        Shop_SetParam(&s->state, &r);
        Pos2 p(0.0f, r.selling * 21.0f);
        Layout_SetPartOffsetNamed(&s->layout, s_shar_32x32_00_6, &p);
        s->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&s->layout, s->cursorPart, &p);
        break;
    case 1:
        if (Layout_GetFrame(&s->layout) == 11)
            Shop_SelectNext(s);
        if (Layout_IsMotionStop(&s->layout))
            Shop_SetPhase(&s->state, 2);
        break;
    case 2:
        {
            ShopParams r = s->params;
            int cur = r.selling;
            int k = MenuInput_SelectUpDownWrap(&cur, 2, 0);
            if (k == 1) {
                Shop_SelectPrev(s);
                r.selling = cur;
                Layout_PlayMotion(&s->layout, 5, 1, 0);
            } else if (k == 2) {
                Shop_SelectNext(s);
                r.selling = cur;
                Layout_PlayMotion(&s->layout, 4, 1, 0);
            }
            Pos2 p(0.0f, cur * 21.0f);
            Layout_SetPartOffsetNamed(&s->layout, s_shar_32x32_00_6, &p);
            Layout_SetPartOffsetNamed(&s->layout, s->cursorPart, &p);
            bool ok = false, back = false;
            if (MenuInput_IsCirclePressed(3)) {
                ok = true;
            } else if (MenuInput_IsCrossPressed(1)) {
                back = true;
                r.f5B = 1;
            }
            Shop_SetParam(&s->state, &r);
            bool voice = false;
            if (back == true) {
                Leave(s);
                FadeRect_FadeOut(&s->fade);
                voice = true;
            } else if (ok == true) {
                switch (r.selling) {
                case 0:
                    Leave(s);
                    break;
                case 1:
                    Leave(s);
                    break;
                default:
                    Leave(s);
                    FadeRect_FadeOut(&s->fade);
                    voice = true;
                    break;
                }
            }
            if (voice)
                Shop_PlayCategoryVoice(s);
            break;
        }
    case 3:
        if (Layout_IsMotionStop(&s->layout))
            Shop_SetPhase(&s->state, 4);
        break;
    case 4:
        {
            ShopParams r = s->params;
            if (r.f5B == 1) {
                r.f59 = 1;
                r.f5B = 0;
            } else {
                switch (r.selling) {
                case 0:
                case 1:
                    Shop_SetState(&s->state, Shop_UpdateCategoryMenu_method, 0);
                    break;
                default:
                    r.f59 = 1;
                    break;
                }
            }
            Shop_SetParam(&s->state, &r);
            break;
        }
    }
}
