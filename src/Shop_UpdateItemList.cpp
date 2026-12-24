#include "game/layout.h"
#include "game/shop.h"
extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct Surf { char p[0x34]; int f34; char q[0x18]; };

struct Scroll { int a, b, c; };
struct Save { char p[0x70]; int f70; };
struct S { char p[0xE0]; char fE0[0x100]; int f1E0; char q0[0x2C]; Scroll f210; char q1[0xC]; char f228[0x78]; char lay[0x1F0]; Surf a490[7], a6C0[7], a8F0[7]; char q[0x190]; char seq[0x10]; int state; Req req; char fD24[0xC]; char fD30[0x90]; const char *fDC0; int fDC4, fDC8, fDCC; char r2[6]; unsigned char fDD6, fDD7, fDD8, fDD9; };
extern int g_SurfaceHidden; extern Save g_Save; extern const char *g_ShopShar32x3212Part, *g_ShopSharCsr02Part; extern const char Shop_UpdateCategoryMenu_method[1];
void Shop_SetupItemList(S *, int); void Shop_SetPhase(void *, int); void Shop_ApplyTransaction(void *); int Layout_IsMotionStop(void *); int MenuInput_IsCirclePressed(int); Shop *Shop_GetItemAt(S *, int); int Shop_IsItemEntryKind2(S *, Shop *); void Se_Play(int); int Shop_CanBuyItem(Shop *, int, int *); void Item_FindOwned(int, int, Shop **, int *); int Shop_IsStockFull(int, int); int Shop_IsSoldOut(int, int); void Shop_PlayCharacterVoice(S *); int MenuInput_IsCrossPressed(unsigned char); int MenuInput_IsSquarePressed(unsigned char); void Shop_SetModeImage(S *); int Shop_CountOwnedItems(S *); void MenuInput_ScrollList(int *, int *, int, int); unsigned int ListCursor_Update(void *, int, int, unsigned char *); void ScrollBar_ToTop(void *); void ScrollBar_ScrollDown(void *, bool); void ScrollBar_ToEnd(void *); void ScrollBar_ScrollUp(void *, bool); void Shop_SetParam(void *, Req *); void Layout_SetPartOffsetNamed(void *, const char *, V *); int Item_GetOwned(int, Shop **, int *); int Shop_CanSellItem(Shop *); int Item_CountOwned(void); void Layout_PlayMotion(void *, int, unsigned char, int); void Shop_SetState(void *, const char *, int); void PopupDialog_SetNoPause(void *, int); void PopupDialog_SetLayer(void *, int); void PopupDialog_SetMode(void *, int); const char *Chunk_Find(void *, int); void PopupDialog_SetText(void *, const char *, int); void Shop_PlayRandomVoice3(S *); void Shop_PlayRandomVoice5(S *); void Shop_SetSoldOut(int, int); void ShopSlot_Set(void *, int, int, int, int); void Shop_UpdateCount(S *, int, int, int, int);
}
inline void Off(Surf *p) { p->f34 |= g_SurfaceHidden; }
extern "C" void Shop_UpdateItemList(S *s)
{
    for (int i = 0; i < 7; i++) {
        Off(&s->a490[i]);
        Off(&s->a6C0[i]);
        Off(&s->a8F0[i]);
    }
    s->fDD6 = 0;
    s->fDD8 = 0;
    switch (s->state) {
    case 0:
        Shop_SetupItemList(s, 0);
        Shop_SetPhase(s->seq, 2);
        break;
    case 1:
        Shop_SetupItemList(s, 4);
        Shop_SetPhase(s->seq, 2);
        Shop_ApplyTransaction(s->f228);
        break;
    case 2:
        s->fDD6 = 1;
        if (Layout_IsMotionStop(s->lay)) {
            Req *q = &s->req;
            if (q->v0 == 0) Shop_SetPhase(s->seq, 3);
            else Shop_SetPhase(s->seq, 4);
        }
        break;
    case 3: {
        s->fDD6 = 1;
        Req r = s->req;
        if (MenuInput_IsCirclePressed(-1)) {
            Shop *it = Shop_GetItemAt(s, r.v4 + r.v5);
            if (it) {
                if (Shop_IsItemEntryKind2(s, it) == 1) {
                    Se_Play(7);
                    Shop_SetPhase(s->seq, 8);
                } else if (Shop_CanBuyItem(it, r.v6, 0) == 1) {
                    Shop *e = 0;
                    int n = 0;
                    Item_FindOwned(it->f0, it->f4, &e, &n);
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
            int n = Shop_CountOwnedItems(s);
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&s->f210, n, m, &hit);
                if (k) {
                    r.v4 = s->f210.a - s->f210.b;
                    r.v5 = s->f210.b;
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
        s->fDD6 = 1;
        Req r = s->req;
        if (MenuInput_IsCirclePressed(-1)) {
            Shop *it = 0;
            int n = 0;
            if (Item_GetOwned(r.v4 + r.v5, &it, &n)) {
                if (Shop_CanSellItem(it) == 1) {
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
        } else if (MenuInput_IsSquarePressed(1)) {
            s->fDCC = !s->fDCC;
            Shop_SetModeImage(s);
        } else {
            int n = Item_CountOwned();
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&s->f210, n, m, &hit);
                if (k) {
                    r.v4 = s->f210.a - s->f210.b;
                    r.v5 = s->f210.b;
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
        s->fDD6 = 1;
        Layout_PlayMotion(s->lay, 9, 1, 0);
        Shop_SetPhase(s->seq, 7);
        break;
    case 6:
        s->fDD6 = 1;
        Layout_PlayMotion(s->lay, 5, 1, 0);
        Shop_SetPhase(s->seq, 7);
        break;
    case 7:
        s->fDD6 = 1;
        if (Layout_IsMotionStop(s->lay)) {
            Req *q = &s->req;
            if (q->v7 < 0 && q->v8 < 0) Shop_SetState(s->seq, Shop_UpdateCategoryMenu_method, 0);
            else Shop_SetPhase(s->seq, 10);
        }
        break;
    case 8:
        s->fDD6 = 1;
        PopupDialog_SetNoPause(s->fE0, 0);
        PopupDialog_SetLayer(s->fE0, 1);
        int id = 10;
        PopupDialog_SetMode(s->fE0, 1);
        PopupDialog_SetText(s->fE0, Chunk_Find(s->fD24, id), 0);
        Shop_SetPhase(s->seq, 9);
        break;
    case 9:
        s->fDD6 = 1;
        if (!s->f1E0) Shop_SetPhase(s->seq, 3);
        break;
    case 10:
        Layout_PlayMotion(s->lay, 1, 1, 0);
        Shop_SetPhase(s->seq, 11);
        const char *mark = g_ShopSharCsr02Part;
        s->fDD9 = 0;
        s->fDC0 = mark;
        break;
    case 11:
        if (Layout_IsMotionStop(s->lay)) {
            Req *q = &s->req;
            if (q->v0 == 0) Shop_SetPhase(s->seq, 12);
            else Shop_SetPhase(s->seq, 13);
        }
        s->fDD8 = 1;
        break;
    case 12: {
        Req *q = &s->req;
        Shop *e = 0;
        int n = 0;
        Item_FindOwned(q->v7, q->v8, &e, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(-1)) {
            int cost;
            done = true;
            cost = 0;
            if (Shop_CanBuyItem(e, q->v6, &cost) == 1) {
                Se_Play(0x1BC);
                Shop_PlayRandomVoice3(s);
                Shop_SetSoldOut(q->v7, q->v8);
                ShopSlot_Set(s->f228, cost, q->v7, q->v8, q->v6);
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (e) {
            int old = q->v6;
            Shop_UpdateCount(s, n, e->indicator.resourceId, e->f0, e->f4);
            Req r = s->req;
            int cnt = r.v6;
            if (g_Save.f70 - e->indicator.resourceId * cnt < 0) r.v6 = old;
            Shop_SetParam(s->seq, &r);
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
            Shop_SetPhase(s->seq, 14);
        }
        break;
    }
    case 13: {
        Req *q = &s->req;
        Shop *e = 0;
        int n = 0;
        Item_FindOwned(q->v7, q->v8, &e, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(3)) {
            done = true;
            Se_Play(0x1BC);
            Shop_PlayRandomVoice5(s);
            int k = q->v6;
            int c = e->indicator.packId;
            c *= k;
            Save *g = &g_Save;
            c = g->f70 + c;
            ShopSlot_Set(s->f228, c, q->v7, q->v8, -k);
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (e) {
                Shop_UpdateCount(s, n, e->indicator.packId, e->f0, e->f4);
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
            Shop_SetPhase(s->seq, 14);
        }
        break;
    }
    case 14:
        s->fDD8 = 1;
        Layout_PlayMotion(s->lay, 6, 1, 0);
        Shop_SetPhase(s->seq, 15);
        break;
    case 15:
        s->fDD8 = 1;
        if (Layout_IsMotionStop(s->lay)) {
            Req r = s->req;
            r.v7 = -1;
            r.v8 = -1;
            r.v6 = 1;
            Shop_SetParam(s->seq, &r);
            Shop_SetPhase(s->seq, 1);
        }
        break;
    }
}
