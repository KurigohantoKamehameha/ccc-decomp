#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct Surf { char p[0x34]; int f34; char q[0x18]; };
struct Item { int a, b; char name[0x48]; int f50, f54; };
struct Scroll { int a, b, c; };
struct Save { char p[0x70]; int f70; };
struct S { char p[0xE0]; char fE0[0x100]; int f1E0; char q0[0x2C]; char q1[0xC]; Scroll f21C; char f228[0x78]; char lay[0x60]; Surf a300[3], a3F0[2]; Surf a490[7], a6C0[7], a8F0[7]; char q[0x190]; char seq[0x10]; int state; Req req; char fD24[0xC]; char fD30[0x90]; const char *fDC0; int fDC4, fDC8, fDCC, fDD0; char r2[2]; unsigned char fDD6, fDD7, fDD8, fDD9; };
extern int D_089BB8A4; extern Save g_Save; extern const char *D_08A28F70, *D_08A28F84, *D_08A28F98, *D_08A28F9C, *D_08A28F74, *D_08A28F80, *D_08A28F7C, *D_08A29028, *D_08A2902C; extern const char D_089BA398[1];
void func_088A71C8(S *, int); void func_088B7E9C(void *, const char *); Item *func_088A6C00(S *, int); int func_088BCF84(Item *, int, int *); void func_088BCD88(int, int, Item **, int *); int Shop_CountOwnedEquips(S *); int func_088BCBEC(int, Item **, int *); int func_088BD140(Item *); int func_088BCB80(void); int func_088BC524(Item *); int func_088BB798(void); int Layout_IsMotionStopAt(void *, int); void func_088AEFE0(S *); int func_088BC498(Item *); int func_088BC20C(int, int); int func_088BC2AC(int, int); void Shop_SetPhase(void *, int); void Shop_ApplyTransaction(void *); int Layout_IsMotionStop(void *); int func_088BB204(int); Item *func_088A6B24(S *, int); int func_088A6E4C(S *, Item *); void Se_Play(int); int func_088BCED4(Item *, int, int *); void func_088BCC3C(int, int, Item **, int *); int func_088BD0EC(int, int); int func_088BD034(int, int); void Shop_PlayCharacterVoice(S *); int func_088BB250(unsigned char); int func_088BB2F8(unsigned char); void func_088A86F8(S *); int Shop_CountOwnedItems(S *); void func_088BB03C(int *, int *, int, int); unsigned int func_088BB928(void *, int, int, unsigned char *); void func_0889CCA4(void *); void func_0889CCF4(void *, bool); void func_0889CCB0(void *); void func_0889CCBC(void *, bool); void Shop_SetParam(void *, Req *); void func_088B7218(void *, const char *, V *); int func_088BCB9C(int, Item **, int *); int func_088BD124(Item *); int func_088BCB64(void); void Layout_PlayMotion(void *, int, unsigned char, int); void Shop_SetState(void *, const char *, int); void func_08874024(void *, int); void func_088740C8(void *, int); void func_0887402C(void *, int); const char *Chunk_Find(void *, int); void func_08873E34(void *, const char *, int); void Shop_PlayRandomVoice3(S *); void Shop_PlayRandomVoice5(S *); void func_088BD0BC(int, int); void ShopSlot_Set(void *, int, int, int, int); void func_088A7474(S *, int, int, int, int);
}
inline void Off(Surf *p) { p->f34 |= D_089BB8A4; }
extern "C" void func_088AAF94(S *s)
{
    for (int i = 0; i < 7; i++) {
        Off(&s->a490[i]);
        Off(&s->a6C0[i]);
        Off(&s->a8F0[i]);
    }
    for (int i = 0; i < 3; i++) Off(&s->a300[i]);
    for (int i = 0; i < 2; i++) Off(&s->a3F0[i]);
    func_088B7E9C(s->lay, D_08A28F98);
    func_088B7E9C(s->lay, D_08A28F9C);
    s->fDD7 = 0;
    s->fDD8 = 0;
    switch (s->state) {
    case 0:
        func_088A71C8(s, 0);
        Shop_SetPhase(s->seq, 2);
        break;
    case 1:
        func_088A71C8(s, 4);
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
        if (func_088BB204(-1)) {
            Item *it = func_088A6C00(s, r.v4 + r.v5);
            if (it) {
                if (func_088BCF84(it, r.v6, 0) == 1) {
                    Item *e = 0;
                    int n = 0;
                    func_088BCD88(it->a, it->b, &e, &n);
                    if (n < 99) {
                        r.v7 = it->a;
                        r.v8 = it->b;
                        r.v6 = 1;
                        Se_Play(3);
                        Shop_SetPhase(s->seq, 6);
                    }
                } else {
                    if (!func_088BD0EC(it->a, it->b) && !func_088BD034(it->a, it->b)) Shop_PlayCharacterVoice(s);
                    Se_Play(7);
                }
            }
        } else if (func_088BB250(1)) {
            Shop_SetPhase(s->seq, 5);
            r.v7 = -1;
            r.v8 = -1;
        } else if (func_088BB2F8(1)) {
            s->fDCC = !s->fDCC;
            func_088A86F8(s);
        } else {
            int n = Shop_CountOwnedEquips(s);
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                func_088BB03C(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = func_088BB928(&s->f21C, n, m, &hit);
                if (k) {
                    r.v4 = s->f21C.a - s->f21C.b;
                    r.v5 = s->f21C.b;
                    if (k == 2) {
                        if (hit) func_0889CCA4(s->fD30);
                        else func_0889CCF4(s->fD30, 1);
                    } else if (k == 1) {
                        if (hit) func_0889CCB0(s->fD30);
                        else func_0889CCBC(s->fD30, 1);
                    }
                }
            }
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v5 * 19.0f);
        func_088B7218(s->lay, D_08A28F70, &p);
        func_088B7218(s->lay, s->fDC0, &p);
        break;
    }
    case 4: {
        s->fDD7 = 1;
        Req r = s->req;
        if (func_088BB204(-1)) {
            Item *it = 0;
            int n = 0;
            if (func_088BCBEC(r.v4 + r.v5, &it, &n)) {
                if (func_088BD140(it)) {
                    r.v7 = it->a;
                    r.v8 = it->b;
                    r.v6 = 1;
                    Se_Play(3);
                    Shop_SetPhase(s->seq, 6);
                } else {
                    Se_Play(7);
                }
            }
        } else if (func_088BB250(1)) {
            Shop_SetPhase(s->seq, 5);
            r.v7 = -1;
            r.v8 = -1;
            r.v6 = 1;
        } else if (func_088BB2F8(1)) {
            s->fDCC = !s->fDCC;
            func_088A86F8(s);
        } else {
            int n = func_088BCB80();
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                func_088BB03C(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = func_088BB928(&s->f21C, n, m, &hit);
                if (k) {
                    r.v4 = s->f21C.a - s->f21C.b;
                    r.v5 = s->f21C.b;
                    if (k == 2) {
                        if (hit) func_0889CCA4(s->fD30);
                        else func_0889CCF4(s->fD30, 1);
                    } else if (k == 1) {
                        if (hit) func_0889CCB0(s->fD30);
                        else func_0889CCBC(s->fD30, 1);
                    }
                }
            }
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v5 * 19.0f);
        func_088B7218(s->lay, D_08A28F70, &p);
        func_088B7218(s->lay, s->fDC0, &p);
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
            if (q->v7 < 0 && q->v8 < 0) Shop_SetState(s->seq, D_089BA398, 0);
            else Shop_SetPhase(s->seq, 8);
        }
        break;
    case 8: {
        Layout_PlayMotion(s->lay, 1, 1, 0);
        Shop_SetPhase(s->seq, 9);
        const char *mark = D_08A28F84;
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
        Item *e = 0;
        int n = 0;
        func_088BCD88(r.v7, r.v8, &e, &n);
        bool done = false;
        bool cancel = false;
        if (e) {
            if (func_088BB204(-1)) {
                int cost;
                done = true;
                cost = 0;
                if (func_088BCF84(e, r.v6, &cost) == 1) {
                    Se_Play(0x1BC);
                    Shop_PlayRandomVoice3(s);
                    func_088BD0BC(r.v7, r.v8);
                    ShopSlot_Set(s->f228, cost, r.v7, r.v8, r.v6);
                }
            } else if (func_088BB250(1)) {
                done = true;
                cancel = true;
            } else {
                int old = r.v6;
                func_088A7474(s, n, e->f50, e->a, e->b);
                Req t = s->req;
                int cnt = t.v6;
                if (g_Save.f70 - e->f50 * cnt < 0) t.v6 = old;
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
        Item *e = 0;
        Req *q = &s->req;
        int n = 0;
        func_088BCD88(q->v7, q->v8, &e, &n);
        if (func_088BC524(e)) n--;
        bool done = false;
        bool cancel = false;
        if (e) {
            if (func_088BB204(3)) {
                done = true;
                Se_Play(0x1BC);
                Shop_PlayRandomVoice5(s);
                int k = q->v6;
                int c = e->f54;
                c *= k;
                Save *g = &g_Save;
                c = g->f70 + c;
                ShopSlot_Set(s->f228, c, q->v7, q->v8, -k);
            } else if (func_088BB250(1)) {
                done = true;
                cancel = true;
            } else {
                func_088A7474(s, n, e->f54, e->a, e->b);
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
        func_088B7218(s->lay, D_08A28F74, &p);
        s->fDC0 = D_08A28F80;
        func_088B7218(s->lay, s->fDC0, &p);
        Layout_PlayMotion(s->lay, 2, 1, 0);
        Shop_SetPhase(s->seq, 15);
        break;
    }
    case 15:
        if (Layout_IsMotionStop(s->lay)) Shop_SetPhase(s->seq, 16);
        break;
    case 16: {
        Req r = s->req;
        if (func_088BB204(3)) {
            if (r.v2 == 0) Shop_SetPhase(s->seq, 17);
            else Shop_SetPhase(s->seq, 18);
        } else if (func_088BB250(1)) {
            r.v2 = 1;
        } else if (func_088BB798()) {
            r.v2 = !r.v2;
        }
        Shop_SetParam(s->seq, &r);
        V p(0.0f, r.v2 * 19.0f);
        func_088B7218(s->lay, D_08A28F74, &p);
        func_088B7218(s->lay, s->fDC0, &p);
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
        s->fDC0 = D_08A28F7C;
        V p(0.0f, r.v3 * 23.0f);
        func_088B7218(s->lay, D_08A29028, &p);
        func_088B7218(s->lay, s->fDC0, &p);
        Layout_PlayMotion(s->lay, 3, 1, 0);
        Shop_SetPhase(s->seq, 22);
        break;
    }
    case 22:
        func_088AEFE0(s);
        if (Layout_IsMotionStop(s->lay)) Shop_SetPhase(s->seq, 23);
        break;
    case 23:
        if (func_088BB204(-1)) {
            Req *q = &s->req;
            int sel = q->v3;
            Item *e = 0;
            int n = 0;
            func_088BCD88(q->v7, q->v8, &e, &n);
            int se = 0x18;
            if (e) {
                if (sel == 0) {
                    if (func_088BC498(e)) {
                        if (func_088BC20C(q->v7, q->v8)) Shop_SetPhase(s->seq, 24);
                        else se = 7;
                    } else {
                        se = 7;
                    }
                } else if (sel == 1) {
                    if (func_088BC498(e)) {
                        if (func_088BC2AC(q->v7, q->v8)) Shop_SetPhase(s->seq, 24);
                        else se = 7;
                    } else {
                        se = 7;
                    }
                }
            }
            Se_Play(se);
        } else if (func_088BB250(1)) {
            Shop_SetPhase(s->seq, 24);
        } else if (func_088BB2F8(1)) {
            s->fDCC = !s->fDCC;
            func_088A86F8(s);
        } else {
            Req r = s->req;
            if (func_088BB798()) r.v3 = !r.v3;
            Shop_SetParam(s->seq, &r);
            Req *q = &s->req;
            V p(0.0f, q->v3 * 23.0f);
            func_088B7218(s->lay, D_08A2902C, &p);
            func_088B7218(s->lay, s->fDC0, &p);
        }
        func_088AEFE0(s);
        break;
    case 24:
        func_088AEFE0(s);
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
            func_088AEFE0(s);
        }
        break;
    }
}
