#include "game/layout.h"
#include "game/shop.h"
extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct Surf { char p[0x34]; int f34; char q[0x18]; };

struct Scroll { int a, b, c; };
struct Save { char p[0x70]; int f70; };
struct S { char p[0xE0]; char fE0[0x100]; int f1E0; char q0[0x2C]; char q1[0xC]; Scroll f21C; char f228[0x78]; char lay[0x60]; Surf a300[3], a3F0[2]; Surf a490[7], a6C0[7], a8F0[7]; char q[0x190]; char seq[0x10]; int state; Req req; char fD24[0xC]; char fD30[0x90]; const char *fDC0; int fDC4, fDC8, fDCC, fDD0; char r2[2]; unsigned char fDD6, fDD7, fDD8, fDD9; };
extern int g_SurfaceHidden; extern Save g_Save; extern const char *g_ShopShar32x3212Part, *g_ShopSharCsr02Part, *g_ShopSlot01Part, *g_ShopSlot02Part, *g_ShopShar32x3203Part, *g_ShopSharCsr01Part, *g_ShopSharCsr00Part, *g_ShopEquipListShar32x3200Part, *g_ShopEquipListShar32x3200Part2; extern const char Shop_UpdateCategoryMenu_method[1];
void Shop_SetupEquipList(S *, int); void Layout_ClearPartColorOverrideNamed(void *, const char *); Shop *Shop_GetEquipAt(S *, int); int Shop_CanBuyEquip(Shop *, int, int *); void Equip_FindOwned(int, int, Shop **, int *); int Shop_CountOwnedEquips(S *); int Equip_GetOwned(int, Shop **, int *); int Shop_CanSellEquip(Shop *); int Equip_CountOwnedAll(void); int Equip_IsEquipped(Shop *); int MenuInput_IsUpDownPressed(void); int Layout_IsMotionStopAt(void *, int); void Shop_DrawEquipSlots(S *); int Equip_IsNotEquipped(Shop *); int Equip_SetSlot0(int, int); int Equip_SetSlot1(int, int); void Shop_SetPhase(void *, int); void Shop_ApplyTransaction(void *); int Layout_IsMotionStop(void *); int MenuInput_IsCirclePressed(int); Shop *Shop_GetItemAt(S *, int); int Shop_IsItemEntryKind2(S *, Shop *); void Se_Play(int); int Shop_CanBuyItem(Shop *, int, int *); void Item_FindOwned(int, int, Shop **, int *); int Shop_IsStockFull(int, int); int Shop_IsSoldOut(int, int); void Shop_PlayCharacterVoice(S *); int MenuInput_IsCrossPressed(unsigned char); int MenuInput_IsSquarePressed(unsigned char); void Shop_SetModeImage(S *); int Shop_CountOwnedItems(S *); void MenuInput_ScrollList(int *, int *, int, int); unsigned int ListCursor_Update(void *, int, int, unsigned char *); void ScrollBar_ToTop(void *); void ScrollBar_ScrollDown(void *, bool); void ScrollBar_ToEnd(void *); void ScrollBar_ScrollUp(void *, bool); void Shop_SetParam(void *, Req *); void Layout_SetPartOffsetNamed(void *, const char *, V *); int Item_GetOwned(int, Shop **, int *); int Shop_CanSellItem(Shop *); int Item_CountOwned(void); void Layout_PlayMotion(void *, int, unsigned char, int); void Shop_SetState(void *, const char *, int); void PopupDialog_SetNoPause(void *, int); void PopupDialog_SetLayer(void *, int); void PopupDialog_SetMode(void *, int); const char *Chunk_Find(void *, int); void PopupDialog_SetText(void *, const char *, int); void Shop_PlayRandomVoice3(S *); void Shop_PlayRandomVoice5(S *); void Shop_SetSoldOut(int, int); void ShopSlot_Set(void *, int, int, int, int); void Shop_UpdateCount(S *, int, int, int, int);
}
inline void Off(Surf *p) { p->f34 |= g_SurfaceHidden; }
extern "C" void Shop_UpdateEquipList(S *s)
{
    for (int i = 0; i < 7; i++) {
        Off(&s->a490[i]);
        Off(&s->a6C0[i]);
        Off(&s->a8F0[i]);
    }
    for (int i = 0; i < 3; i++) Off(&s->a300[i]);
    for (int i = 0; i < 2; i++) Off(&s->a3F0[i]);
    Layout_ClearPartColorOverrideNamed(s->lay, g_ShopSlot01Part);
    Layout_ClearPartColorOverrideNamed(s->lay, g_ShopSlot02Part);
    s->fDD7 = 0;
    s->fDD8 = 0;
    switch (s->state) {
    case 0:
        Shop_SetupEquipList(s, 0);
        Shop_SetPhase(s->seq, 2);
        break;
    case 1:
        Shop_SetupEquipList(s, 4);
        Shop_SetPhase(s->seq, 2);
        Shop_ApplyTransaction(s->f228);
        break;
    case 2:
        s->fDD7 = 1;
        if (Layout_IsMotionStop(s->lay)) {
            Req *q = &s->req;
            if (q->v0 == 0) Shop_SetPhase(s->seq, 3);
            else Shop_SetPhase(s->seq, 4);
        }
        break;
    case 3: {
        s->fDD7 = 1;
        Req r = s->req;
        if (MenuInput_IsCirclePressed(-1)) {
            Shop *it = Shop_GetEquipAt(s, r.v4 + r.v5);
            if (it) {
                if (Shop_CanBuyEquip(it, r.v6, 0) == 1) {
                    Shop *e = 0;
                    int n = 0;
                    Equip_FindOwned(it->f0, it->f4, &e, &n);
                    if (n < 99) {
                        r.v7 = it->f0;
                        r.v8 = it->f4;
                        r.v6 = 1;
                        Se_Play(3);
                        Shop_SetPhase(s->seq, 6);
                    }
                } else {
                    if (!Shop_IsStockFull(it->f0, it->f4) && !Shop_IsSoldOut(it->f0, it->f4)) Shop_PlayCharacterVoice(s);
                    Se_Play(7);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(s->seq, 5);
            r.v7 = -1;
            r.v8 = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            s->fDCC = !s->fDCC;
            Shop_SetModeImage(s);
        } else {
            int n = Shop_CountOwnedEquips(s);
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&s->f21C, n, m, &hit);
                if (k) {
                    r.v4 = s->f21C.a - s->f21C.b;
                    r.v5 = s->f21C.b;
                    if (k == 2) {
                        if (hit) ScrollBar_ToTop(s->fD30);
                        else ScrollBar_ScrollDown(s->fD30, 1);
                    } else if (k == 1) {
                        if (hit) ScrollBar_ToEnd(s->fD30);
                        else ScrollBar_ScrollUp(s->fD30, 1);
                    }
                }
            }
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v5 * 19.0f);
        Layout_SetPartOffsetNamed(s->lay, g_ShopShar32x3212Part, &p);
        Layout_SetPartOffsetNamed(s->lay, s->fDC0, &p);
        break;
    }
    case 4: {
        s->fDD7 = 1;
        Req r = s->req;
        if (MenuInput_IsCirclePressed(-1)) {
            Shop *it = 0;
            int n = 0;
            if (Equip_GetOwned(r.v4 + r.v5, &it, &n)) {
                if (Shop_CanSellEquip(it)) {
                    r.v7 = it->f0;
                    r.v8 = it->f4;
                    r.v6 = 1;
                    Se_Play(3);
                    Shop_SetPhase(s->seq, 6);
                } else {
                    Se_Play(7);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(s->seq, 5);
            r.v7 = -1;
            r.v8 = -1;
            r.v6 = 1;
        } else if (MenuInput_IsSquarePressed(1)) {
            s->fDCC = !s->fDCC;
            Shop_SetModeImage(s);
        } else {
            int n = Equip_CountOwnedAll();
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&s->f21C, n, m, &hit);
                if (k) {
                    r.v4 = s->f21C.a - s->f21C.b;
                    r.v5 = s->f21C.b;
                    if (k == 2) {
                        if (hit) ScrollBar_ToTop(s->fD30);
                        else ScrollBar_ScrollDown(s->fD30, 1);
                    } else if (k == 1) {
                        if (hit) ScrollBar_ToEnd(s->fD30);
                        else ScrollBar_ScrollUp(s->fD30, 1);
                    }
                }
            }
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v5 * 19.0f);
        Layout_SetPartOffsetNamed(s->lay, g_ShopShar32x3212Part, &p);
        Layout_SetPartOffsetNamed(s->lay, s->fDC0, &p);
        break;
    }
    case 5:
        s->fDD7 = 1;
        Layout_PlayMotion(s->lay, 9, 1, 0);
        Shop_SetPhase(s->seq, 7);
        break;
    case 6:
        s->fDD7 = 1;
        Layout_PlayMotion(s->lay, 5, 1, 0);
        Shop_SetPhase(s->seq, 7);
        break;
    case 7:
        s->fDD7 = 1;
        if (Layout_IsMotionStop(s->lay)) {
            Req *q = &s->req;
            if (q->v7 < 0 && q->v8 < 0) Shop_SetState(s->seq, Shop_UpdateCategoryMenu_method, 0);
            else Shop_SetPhase(s->seq, 8);
        }
        break;
    case 8: {
        Layout_PlayMotion(s->lay, 1, 1, 0);
        Shop_SetPhase(s->seq, 9);
        const char *mark = g_ShopSharCsr02Part;
        s->fDD9 = 0;
        s->fDC0 = mark;
        break;
    }
    case 9:
        if (Layout_IsMotionStop(s->lay)) {
            Req *q = &s->req;
            if (q->v0 == 0) Shop_SetPhase(s->seq, 10);
            else Shop_SetPhase(s->seq, 11);
        }
        s->fDD8 = 1;
        break;
    case 10: {
        Req r = s->req;
        Shop *e = 0;
        int n = 0;
        Equip_FindOwned(r.v7, r.v8, &e, &n);
        bool done = false;
        bool cancel = false;
        if (e) {
            if (MenuInput_IsCirclePressed(-1)) {
                int cost;
                done = true;
                cost = 0;
                if (Shop_CanBuyEquip(e, r.v6, &cost) == 1) {
                    Se_Play(0x1BC);
                    Shop_PlayRandomVoice3(s);
                    Shop_SetSoldOut(r.v7, r.v8);
                    ShopSlot_Set(s->f228, cost, r.v7, r.v8, r.v6);
                }
            } else if (MenuInput_IsCrossPressed(1)) {
                done = true;
                cancel = true;
            } else {
                int old = r.v6;
                Shop_UpdateCount(s, n, (*(int *)&e->indicator.mob), e->f0, e->f4);
                Req t = s->req;
                int cnt = t.v6;
                if (g_Save.f70 - (*(int *)&e->indicator.mob) * cnt < 0) t.v6 = old;
                Shop_SetParam(s->seq, &t);
                s->fDD8 = 1;
            }
        }
        if (done) {
            if (cancel == true) {
                Req r = s->req;
                r.v7 = -1;
                r.v8 = -1;
                Shop_SetParam(s->seq, &r);
            }
            Shop_SetPhase(s->seq, 12);
        }
        break;
    }
    case 11: {
        Shop *e = 0;
        Req *q = &s->req;
        int n = 0;
        Equip_FindOwned(q->v7, q->v8, &e, &n);
        if (Equip_IsEquipped(e)) n--;
        bool done = false;
        bool cancel = false;
        if (e) {
            if (MenuInput_IsCirclePressed(3)) {
                done = true;
                Se_Play(0x1BC);
                Shop_PlayRandomVoice5(s);
                int k = q->v6;
                int c = (*(int *)&e->indicator.flags);
                c *= k;
                Save *g = &g_Save;
                c = g->f70 + c;
                ShopSlot_Set(s->f228, c, q->v7, q->v8, -k);
            } else if (MenuInput_IsCrossPressed(1)) {
                done = true;
                cancel = true;
            } else {
                Shop_UpdateCount(s, n, (*(int *)&e->indicator.flags), e->f0, e->f4);
                s->fDD8 = 1;
            }
        }
        if (done) {
            if (cancel) {
                Req r = s->req;
                r.v7 = -1;
                r.v8 = -1;
                Shop_SetParam(s->seq, &r);
            }
            Shop_SetPhase(s->seq, 12);
        }
        break;
    }
    case 12:
        s->fDD8 = 1;
        Layout_PlayMotion(s->lay, 6, 1, 0);
        Shop_SetPhase(s->seq, 13);
        break;
    case 13:
        s->fDD8 = 1;
        if (Layout_IsMotionStop(s->lay)) {
            Req r = s->req;
            if (r.v0 == 0 && (r.v7 | r.v8) >= 0) {
                Shop_ApplyTransaction(s->f228);
                Shop_SetPhase(s->seq, 14);
                r.v6 = 1;
                Shop_SetParam(s->seq, &r);
            } else {
                Shop_SetPhase(s->seq, 1);
                r.v7 = -1;
                r.v8 = -1;
                r.v6 = 1;
                Shop_SetParam(s->seq, &r);
            }
        }
        break;
    case 14: {
        Req r = s->req;
        r.v2 = 0;
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v2 * 19.0f);
        Layout_SetPartOffsetNamed(s->lay, g_ShopShar32x3203Part, &p);
        s->fDC0 = g_ShopSharCsr01Part;
        Layout_SetPartOffsetNamed(s->lay, s->fDC0, &p);
        Layout_PlayMotion(s->lay, 2, 1, 0);
        Shop_SetPhase(s->seq, 15);
        break;
    }
    case 15:
        if (Layout_IsMotionStop(s->lay)) Shop_SetPhase(s->seq, 16);
        break;
    case 16: {
        Req r = s->req;
        if (MenuInput_IsCirclePressed(3)) {
            if (r.v2 == 0) Shop_SetPhase(s->seq, 17);
            else Shop_SetPhase(s->seq, 18);
        } else if (MenuInput_IsCrossPressed(1)) {
            r.v2 = 1;
        } else if (MenuInput_IsUpDownPressed()) {
            r.v2 = !r.v2;
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v2 * 19.0f);
        Layout_SetPartOffsetNamed(s->lay, g_ShopShar32x3203Part, &p);
        Layout_SetPartOffsetNamed(s->lay, s->fDC0, &p);
        break;
    }
    case 17:
        Layout_PlayMotion(s->lay, 7, 1, 0);
        Shop_SetPhase(s->seq, 19);
        break;
    case 18:
        Layout_PlayMotion(s->lay, 2, 1, 1);
        Shop_SetPhase(s->seq, 20);
        break;
    case 19:
        if (Layout_IsMotionStopAt(s->lay, 7)) {
            Req *q = &s->req;
            if (q->v2 == 0) Shop_SetPhase(s->seq, 21);
            else Shop_SetPhase(s->seq, 1);
        }
        break;
    case 20:
        if (Layout_IsMotionStopAt(s->lay, 2)) Shop_SetPhase(s->seq, 1);
        break;
    case 21: {
        Req r = s->req;
        r.v3 = 0;
        r.c2 = 1;
        Shop_SetParam(s->seq, &r);
        s->fDC0 = g_ShopSharCsr00Part;
        V p(0.0f, r.v3 * 23.0f);
        Layout_SetPartOffsetNamed(s->lay, g_ShopEquipListShar32x3200Part, &p);
        Layout_SetPartOffsetNamed(s->lay, s->fDC0, &p);
        Layout_PlayMotion(s->lay, 3, 1, 0);
        Shop_SetPhase(s->seq, 22);
        break;
    }
    case 22:
        Shop_DrawEquipSlots(s);
        if (Layout_IsMotionStop(s->lay)) Shop_SetPhase(s->seq, 23);
        break;
    case 23:
        if (MenuInput_IsCirclePressed(-1)) {
            Req *q = &s->req;
            int sel = q->v3;
            Shop *e = 0;
            int n = 0;
            Equip_FindOwned(q->v7, q->v8, &e, &n);
            int se = 0x18;
            if (e) {
                if (sel == 0) {
                    if (Equip_IsNotEquipped(e)) {
                        if (Equip_SetSlot0(q->v7, q->v8)) Shop_SetPhase(s->seq, 24);
                        else se = 7;
                    } else {
                        se = 7;
                    }
                } else if (sel == 1) {
                    if (Equip_IsNotEquipped(e)) {
                        if (Equip_SetSlot1(q->v7, q->v8)) Shop_SetPhase(s->seq, 24);
                        else se = 7;
                    } else {
                        se = 7;
                    }
                }
            }
            Se_Play(se);
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(s->seq, 24);
        } else if (MenuInput_IsSquarePressed(1)) {
            s->fDCC = !s->fDCC;
            Shop_SetModeImage(s);
        } else {
            Req r = s->req;
            if (MenuInput_IsUpDownPressed()) r.v3 = !r.v3;
            Shop_SetParam(s->seq, &r);
            Req *q = &s->req;
            V p(0.0f, q->v3 * 23.0f);
            Layout_SetPartOffsetNamed(s->lay, g_ShopEquipListShar32x3200Part2, &p);
            Layout_SetPartOffsetNamed(s->lay, s->fDC0, &p);
        }
        Shop_DrawEquipSlots(s);
        break;
    case 24:
        Shop_DrawEquipSlots(s);
        if (--s->fDD0 < 0) {
            Layout_PlayMotion(s->lay, 8, 1, 0);
            Shop_SetPhase(s->seq, 25);
            s->fDD0 = 4;
        }
        break;
    case 25:
        if (Layout_IsMotionStop(s->lay)) {
            Req r = s->req;
            r.c2 = 0;
            r.v7 = -1;
            r.v8 = -1;
            r.v6 = 1;
            Shop_SetParam(s->seq, &r);
            Shop_SetPhase(s->seq, 1);
        } else {
            Shop_DrawEquipSlots(s);
        }
        break;
    }
}
