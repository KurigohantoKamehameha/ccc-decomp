#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/shop.h"
extern "C" {
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };


extern const char *g_ShopShopCgr02Part, *g_ShopSharCsr00Part, *g_ShopShopTtl00Part; extern int g_LayoutHidden; extern const char Shop_UpdateTopMenu_method[1], Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1], s_shar_32x32_00_6[1];
void Layout_SetPartNamed(void *, const char *, int); void Layout_ClearFlags(void *, int); void Layout_SetFlags(void *, int); void Layout_ResetParts(void *); bool Shop_IsPrevState(void *, const char *); void Layout_PlayMotion(void *, int, int, int); void Shop_SetPhase(void *, int); void FadeRect_FadeIn(void *); void FadeRect_FadeOut(void *); void Shop_SetParam(void *, const ShopParams *); void Layout_SetPartOffsetNamed(void *, const char *, Pos2 *); int Layout_GetFrame(void *); void ShopPanel_SelectNext(Shop *); void ShopPanel_SelectPrev(Shop *); int Layout_IsMotionStop(void *); int MenuInput_SelectUpDownWrap(int *, int, int); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); void Shop_PlayCategoryVoice(Shop *); void Shop_SetState(void *, const char *, int);
}
inline void Leave(Shop *s, int m)
{
    Shop_SetPhase(&s->state, 3);
    Layout_PlayMotion(&s->layout, m, 1, 0);
    ShopPanel_SelectNext(s);
}
extern "C" void Shop_UpdateCategoryMenu(Shop *shop)
{
    switch (shop->state.phase) {
    case 0:
        ShopParams r = shop->params;
        Layout_SetPartNamed(&shop->layout, g_ShopShopCgr02Part, 0x1300030);
        Layout_SetPartNamed(&shop->layout, g_ShopShopTtl00Part, r.selling == 0 ? 0x130002D : 0x130002E);
        Layout_ClearFlags(&shop->layout, g_LayoutHidden);
        Layout_SetFlags(&shop->listLayout, g_LayoutHidden);
        int m = 1;
        if (Shop_IsPrevState(&shop->state, Shop_UpdateItemList_method) || Shop_IsPrevState(&shop->state, Shop_UpdateEquipList_method))
            m = 2;
        Layout_ResetParts(&shop->layout);
        Layout_PlayMotion(&shop->layout, m, 1, 0);
        Pos2 p(0.0f, r.menuRow * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, &p);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, &p);
        Shop_SetPhase(&shop->state, 1);
        break;
    case 1:
        {
            int m = Layout_GetFrame(&shop->layout);
            int st = shop->layout.motion;
            if (m == 11 && st == 2)
                ShopPanel_SelectNext(shop);
        }
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2:
        {
            ShopParams r = shop->params;
            int cur = r.menuRow;
            int k = MenuInput_SelectUpDownWrap(&cur, 2, 0);
            if (k == 1) {
                ShopPanel_SelectPrev(shop);
                r.menuRow = cur;
                Layout_PlayMotion(&shop->layout, 7, 1, 0);
            } else if (k == 2) {
                ShopPanel_SelectNext(shop);
                r.menuRow = cur;
                Layout_PlayMotion(&shop->layout, 6, 1, 0);
            }
            Pos2 p(0.0f, cur * 21.0f);
            Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, &p);
            Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, &p);
            bool ok = false, back = false;
            if (MenuInput_IsCirclePressed(3)) {
                ok = true;
            } else if (MenuInput_IsCrossPressed(1)) {
                back = true;
                r.f5C.v = 1;
            }
            Shop_SetParam(&shop->state, &r);
            if (back == true) {
                Leave(shop, 10);
            } else if (ok == true) {
                switch (r.menuRow) {
                case 0:
                    Leave(shop, 9);
                    break;
                default:
                    Leave(shop, 10);
                    break;
                case 1:
                    Leave(shop, 9);
                    break;
                }
            }
            break;
        }
    case 3:
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 4);
        break;
    case 4:
        {
            ShopParams r = shop->params;
            if (r.f5C.v == 1) {
                r.menuRow = 0;
                r.f5C.v = 0;
                Shop_SetState(&shop->state, Shop_UpdateTopMenu_method, 0);
            } else {
                switch (r.menuRow) {
                case 0:
                    Shop_SetState(&shop->state, Shop_UpdateItemList_method, 0);
                    break;
                case 1:
                    Shop_SetState(&shop->state, Shop_UpdateEquipList_method, 0);
                    break;
                default:
                    r.menuRow = 0;
                    Shop_SetState(&shop->state, Shop_UpdateTopMenu_method, 0);
                    break;
                }
            }
            r.scroll = 0;
            r.row = 0;
            Shop_SetParam(&shop->state, &r);
            break;
        }
    }
}
