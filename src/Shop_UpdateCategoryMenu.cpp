#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } V(int n) { x = 0.0f; y = n * 21.0f; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char name[0x30]; unsigned char a, b, c, d; Uc e; };
struct S { char p[0xB0]; char fB0[0x190]; char lay[8]; int f248; char lay2[0x54]; char l2A0[0xA10]; char seq[0x10]; int state; Req req; char q[0x9C]; const char *cursorPart; };
extern const char *g_ShopShopCgr02Part, *g_ShopSharCsr00Part, *g_ShopShopTtl00Part; extern int g_LayoutHidden; extern const char Shop_UpdateTopMenu_method[1], Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1], s_shar_32x32_00_6[1];
void Layout_SetPartNamed(void *, const char *, int); void Layout_ClearFlags(void *, int); void Layout_SetFlags(void *, int); void Layout_ResetParts(void *); bool Shop_IsPrevState(void *, const char *); void Layout_PlayMotion(void *, int, int, int); void Shop_SetPhase(void *, int); void FadeRect_FadeIn(void *); void FadeRect_FadeOut(void *); void Shop_SetParam(void *, const Req *); void Layout_SetPartOffsetNamed(void *, const char *, V *); int Layout_GetFrame(void *); void ShopPanel_SelectNext(S *); void ShopPanel_SelectPrev(S *); int Layout_IsMotionStop(void *); int MenuInput_SelectUpDownWrap(int *, int, int); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); void Shop_PlayCategoryVoice(S *); void Shop_SetState(void *, const char *, int);
}
inline void Leave(S *s, int m)
{
    Shop_SetPhase(s->seq, 3);
    Layout_PlayMotion(s->lay, m, 1, 0);
    ShopPanel_SelectNext(s);
}
extern "C" void Shop_UpdateCategoryMenu(S *shop)
{
    switch (shop->state) {
    case 0:
        Req r = shop->req;
        Layout_SetPartNamed(shop->lay, g_ShopShopCgr02Part, 0x1300030);
        Layout_SetPartNamed(shop->lay, g_ShopShopTtl00Part, r.v0 == 0 ? 0x130002D : 0x130002E);
        Layout_ClearFlags(shop->lay, g_LayoutHidden);
        Layout_SetFlags(shop->l2A0, g_LayoutHidden);
        int m = 1;
        if (Shop_IsPrevState(shop->seq, Shop_UpdateItemList_method) || Shop_IsPrevState(shop->seq, Shop_UpdateEquipList_method))
            m = 2;
        Layout_ResetParts(shop->lay);
        Layout_PlayMotion(shop->lay, m, 1, 0);
        V p(0.0f, r.v1 * 21.0f);
        Layout_SetPartOffsetNamed(shop->lay, s_shar_32x32_00_6, &p);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(shop->lay, shop->cursorPart, &p);
        Shop_SetPhase(shop->seq, 1);
        break;
    case 1:
        {
            int m = Layout_GetFrame(shop->lay);
            int st = shop->f248;
            if (m == 11 && st == 2)
                ShopPanel_SelectNext(shop);
        }
        if (Layout_IsMotionStop(shop->lay))
            Shop_SetPhase(shop->seq, 2);
        break;
    case 2:
        {
            Req r = shop->req;
            int cur = r.v1;
            int k = MenuInput_SelectUpDownWrap(&cur, 2, 0);
            if (k == 1) {
                ShopPanel_SelectPrev(shop);
                r.v1 = cur;
                Layout_PlayMotion(shop->lay, 7, 1, 0);
            } else if (k == 2) {
                ShopPanel_SelectNext(shop);
                r.v1 = cur;
                Layout_PlayMotion(shop->lay, 6, 1, 0);
            }
            V p(0.0f, cur * 21.0f);
            Layout_SetPartOffsetNamed(shop->lay, s_shar_32x32_00_6, &p);
            Layout_SetPartOffsetNamed(shop->lay, shop->cursorPart, &p);
            bool ok = false, back = false;
            if (MenuInput_IsCirclePressed(3)) {
                ok = true;
            } else if (MenuInput_IsCrossPressed(1)) {
                back = true;
                r.e.v = 1;
            }
            Shop_SetParam(shop->seq, &r);
            if (back == true) {
                Leave(shop, 10);
            } else if (ok == true) {
                switch (r.v1) {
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
        if (Layout_IsMotionStop(shop->lay))
            Shop_SetPhase(shop->seq, 4);
        break;
    case 4:
        {
            Req r = shop->req;
            if (r.e.v == 1) {
                r.v1 = 0;
                r.e.v = 0;
                Shop_SetState(shop->seq, Shop_UpdateTopMenu_method, 0);
            } else {
                switch (r.v1) {
                case 0:
                    Shop_SetState(shop->seq, Shop_UpdateItemList_method, 0);
                    break;
                case 1:
                    Shop_SetState(shop->seq, Shop_UpdateEquipList_method, 0);
                    break;
                default:
                    r.v1 = 0;
                    Shop_SetState(shop->seq, Shop_UpdateTopMenu_method, 0);
                    break;
                }
            }
            r.v4 = 0;
            r.v5 = 0;
            Shop_SetParam(shop->seq, &r);
            break;
        }
    }
}
