#include "game/layout.h"

union Color
{
    struct { unsigned char r, g, b, a; };
    unsigned int v;
    unsigned int Get() const { return v; }
};
struct __attribute__((aligned(16))) P2 { float x, y, z; };
struct Act { int type, f4, f8, fC; };
struct Osc
{
    float v;
    float Get() const { const Osc *o = this; return o->v; }
    int Val(int up, float lo, float hi) const
    {
        int r;
        if (up) r = (int)(Get() * (hi - lo) + lo);
        else r = (int)(Get() * (lo - hi) + hi);
        return r;
    }
};
struct Side
{
    int hand[6];
    char p18[0x18];
    bool f30[6];
    char p36[6];
    bool f3C[6];
    char p42[6];
    int f48;
    char p4C[0xAC];
    int fF8;
    Act act;
};
struct Unit
{
    char p0[0x158];
    int f158;
    char p15C[0x20];
    int f17C;
    int Lim() const { return f17C; }
    bool Is(int m) const { return (f158 & m) != 0; }
};
struct Battle
{
    char p0[0xF4];
    Unit *units[4];
    Side side[2];
    char p31C[8];
    int f324;
    Side *Sides() { return side; }
    Unit *Get(int i) const { return (i < 0 || i >= 4) ? 0 : units[i]; }
    int Turn() const { return f324; }
    const Act &RA(int i) const { return *(const Act *)((const char *)this + 0x200 + i * 0x10C); }
};
struct S
{
    char p0[0x7CC];
    bool f7CC, f7CD;
    char p7CE[6];
    float f7D4;
    Osc f7D8;
    char p7DC[0xC];
    int f7E8, f7EC;
    char p7F0[0x2C];
    int f81C;
    char p820[0x18];
    bool f838;
};
struct MsgTable { int a[5]; };
struct MsgTail { int a[3]; int v[2]; };
extern "C" {
extern MsgTable D_08A2D690;
extern const char D_089B1EF8[1], D_089B1F00[1], D_089B1F0C[1], D_089B1F18[1], D_089B1F24[1], D_089B1F30[1], D_089B1F54[1], D_089B1D44[1], D_089B1D50[1], D_089B1D5C[1], D_089B1D68[1], D_089B1D78[1], D_089B1C68[1];
extern const int D_089B1F3C[6];
extern const char *D_08A286BC[6], *D_08A286D4[6], *D_08A286EC[6], *D_08A28704[6], *D_08A2871C[6], *D_08A28734[6];
extern const char *D_08A2874C, *D_08A28750, *D_08A28754;
extern int D_08A28758;
void func_088554BC(void *, int, P2 *, Color *);
Battle *Battle_Get(void);
Unit *func_0884C6D0(int);
void Layout_ShowPartNamed(void *, const char *, bool);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, P2 *);
Color Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartNamed(void *, const char *, int);
int func_08854B0C(float, float, float, float, float, unsigned int, int, int, int, int, int, bool, bool);
bool func_0884DFA4(Battle *, int);
bool func_08856D9C(void *);
bool func_0884B8CC(int);
bool func_0884B8E0(int);
int func_08851C5C(Battle *, int *);
int Layout_GetPartPriorityNamed(void *, const char *);
Color func_08861938(void *, int, int);
void Layout_SetPartColorNamed(void *, const char *, Color);
}
inline int IH(const Side *p, int k, int i) { return p[k].hand[i]; }
inline bool II(const Side *p, int k, int i) { return p[k].f30[i]; }
inline bool IU(const Side *p, int k, int i) { return p[k].f3C[i]; }
inline int TyP(const Act *a) { return a->type; }
inline Act Vp(const Act *a) { return *a; }
extern "C" void func_0885C038(S *s)
{
    P2 pos; Color col;
    pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
    func_088554BC(s, ((const MsgTail *)&D_08A2D690)->v[0], &pos, &col);
    Battle *b = Battle_Get();
    if (!b) return;
    Unit *unit = func_0884C6D0(0);
    if (!unit) return;
    bool tg = unit->Is(8);
    Layout_ShowPartNamed(s, D_089B1EF8, tg);
    Side *side = b->Sides();
    P2 base; P2 *bp = &base;
    base.x = 0.0f; base.y = 0.0f;
    for (int i = 0; i < 3; i++) {
        bool on = false, fl = false;
        if (i == 0) {
            on = side[0].f48 == 1;
            if (unit) {
                fl = unit->Is(2);
                Layout_ShowPartNamed(s, D_089B1F00, fl);
                P2 p; p.x = 0.0f; p.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_08A2874C), &p);
                Color c; c = Layout_GetPartColorNamed(s, D_08A2874C);
                func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F4002E, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed(s, D_089B1F0C, 0x1F4006D);
                    P2 q; q.x = 0.0f; q.y = 0.0f;
                    Layout_GetPartPos(s, Layout_FindPart(s, D_089B1F18), &q);
                    base.x = q.x - 32.0f;
                    base.y = q.y + 14.0f;
                }
            }
        } else if (i == 1) {
            on = side[0].f48 == 2;
            if (unit) {
                fl = unit->Is(1);
                Layout_ShowPartNamed(s, D_089B1F24, fl);
                P2 p; p.x = 0.0f; p.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_08A28750), &p);
                Color c; c = Layout_GetPartColorNamed(s, D_08A28750);
                func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F40030, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed(s, D_089B1F0C, 0x1F4006F);
                    P2 q; q.x = 0.0f; q.y = 0.0f;
                    Layout_GetPartPos(s, Layout_FindPart(s, D_089B1F18), &q);
                    base.x = q.x - 1.0f;
                    base.y = q.y - 31.0f;
                }
            }
        } else if (i == 2) {
            on = side[0].f48 == 3;
            if (unit) {
                fl = unit->Is(4);
                Layout_ShowPartNamed(s, D_089B1F30, fl);
                P2 p; p.x = 0.0f; p.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_08A28754), &p);
                Color c; c = Layout_GetPartColorNamed(s, D_08A28754);
                func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F4002F, 0, 12, true, true);
                if (on) {
                    Layout_SetPartNamed(s, D_089B1F0C, 0x1F4006E);
                    P2 q; q.x = 0.0f; q.y = 0.0f;
                    Layout_GetPartPos(s, Layout_FindPart(s, D_089B1F18), &q);
                    base.x = q.x + 29.0f;
                    base.y = q.y + 14.0f;
                }
            }
        }
        if (on) {
            int al = s->f7D8.Val(s->f7CD, 0.0f, 255.0f);
            if (fl) func_08854B0C(base.x, base.y, 1.0f, 1.0f, 0.0f, al << 24 | 0xFF5D9C, 0x100, 0, 0x1F4006A, 0, 12, true, true);
            else func_08854B0C(base.x, base.y, 1.0f, 1.0f, 0.0f, al << 24 | 0x9196FF, 0x100, 0, 0x1F4006A, 0, 12, true, true);
        }
    }
    for (unsigned int i = 0; i < 6; i++) Layout_SetPartNamed(s, D_08A286BC[i], -1);
    for (unsigned int i = 0; i < 6; i++) Layout_SetPartNamed(s, D_08A286D4[i], -1);
    for (unsigned int i = 0; i < 6; i++) Layout_SetPartNamed(s, D_08A28704[i], -1);
    for (unsigned int i = 0; i < 6; i++) Layout_SetPartNamed(s, D_08A2871C[i], -1);
    int idx = s->f7E8;
    if (idx < 0) idx = 0;
    else if (idx >= sizeof(D_089B1F3C) / sizeof(D_089B1F3C[0])) idx = 5;
    Layout_SetPartNamed(s, D_089B1F54, D_089B1F3C[idx]);
    func_088554BC(s, D_08A2D690.a[4], &pos, &col);
    if (unit && unit->Is(8))
        func_08854B0C(pos.x - 109.0f, pos.y + 55.0f, 1.0f, 1.0f, 0.0f, col.a << 24 | 0xFFFFFF, 0x100, 0, 0x1F400AB, 0, 12, true, true);
    int cnt = 0;
    for (int n = 0; n < 6; n++) {
        Side *sd = side;
        bool cur = n == b->Turn();
        bool ex;
        int hand[2];
        bool hid[2];
        bool hit[2];
        bool miss[2];
        const Act *q = 0;
        for (int k = 0; k < 2; k++) {
            hand[k] = IH(sd, k, n);
            hid[k] = k == 1 ? II(sd, k, n) : false;
            hit[k] = false;
            miss[k] = false;
            ex = func_0884DFA4(b, n);
            if (sd[k].fF8 == n) {
                q = &b->RA(k);
                int ty = TyP(q);
                Act act = Vp(q);
                if (ty == 0) hit[k] = true;
                else if (ty == 1) miss[k] = true;
            }
            if (s->f838 && k == 1 && !hid[k]) {
                if (s->f81C < cnt) hid[k] = true;
                cnt++;
            }
        }
        const Act *last = q;
        if (cur && !(s->f7EC & 1) && func_08856D9C(s)) {
            P2 p; p.x = 0.0f; p.y = 0.0f;
            Layout_GetPartPos(s, Layout_FindPart(s, D_089B1D44), &p);
            p.y += n * 32.0f;
            Color c; c = Layout_GetPartColorNamed(s, D_089B1D44);
            func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0x100, 0, 0x1F40022, 0, 0, true, true);
        }
        int res = 3;
        if (hand[0]) {
            if (hid[1]) res = 4;
            else res = func_0884B8CC(hand[0]) || func_0884B8CC(hand[1]) ? 4 : func_08851C5C(b, hand);
        }
        for (int j = 0; j < 2; j++) {
            const int mark = 0x1F40005;
            Unit *u = b->Get(j);
            Unit *v = u;
            if (j == 0) {
                P2 p; p.x = 0.0f; p.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_089B1D50), &p);
                p.y += n * 32.0f;
                Color c; c = Layout_GetPartColorNamed(s, D_089B1D50);
                P2 q; q.x = 0.0f; q.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_089B1D5C), &q);
                q.y += n * 32.0f;
                Color d; d = Layout_GetPartColorNamed(s, D_089B1D5C);
                if (miss[j]) {
                    func_08854B0C(q.x, q.y, 1.0f, 1.0f, 0.0f, d.Get(), 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F4001B, 0, 12, true, true);
                } else if (hit[j]) {
                    func_08854B0C(q.x, q.y, 1.0f, 1.0f, 0.0f, d.Get(), 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F4001C, 0, 12, true, true);
                }
            } else if (j == 1) {
                P2 p; p.x = 0.0f; p.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_089B1D68), &p);
                p.y += n * 32.0f;
                Color c; c = Layout_GetPartColorNamed(s, D_089B1D68);
                P2 q; q.x = 0.0f; q.y = 0.0f;
                Layout_GetPartPos(s, Layout_FindPart(s, D_089B1D78), &q);
                q.y += n * 32.0f;
                Color d; d = Layout_GetPartColorNamed(s, D_089B1D78);
                if (miss[j]) {
                    func_08854B0C(q.x, q.y, 1.0f, 1.0f, 0.0f, d.Get(), 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F4001B, 0, 12, true, true);
                } else if (hit[j]) {
                    func_08854B0C(q.x, q.y, 1.0f, 1.0f, 0.0f, d.Get(), 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F4001C, 0, 12, true, true);
                } else if (ex) {
                    func_08854B0C(q.x, q.y, 1.0f, 1.0f, 0.0f, d.Get(), 0x100, 0, 0x1F400B3, 0, 12, true, true);
                    func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, 0x1F400CC, 0, 12, true, true);
                }
            }
            if (j == 0) {
                int tex = -1;
                Color c; c.v = 0;
                switch (res) {
                case 0: c.r = 6; c.g = 255; c.b = 172; tex = 0x1F40064; break;
                case 1: c.r = 6; c.g = 255; c.b = 172; tex = 0x1F40065; break;
                case 2: c.r = 255; c.g = 159; c.b = 31; tex = 0x1F40066; break;
                }
                if (tex != -1) {
                    P2 p; p.x = 0.0f; p.y = 0.0f;
                    Layout_GetPartPos(s, Layout_FindPart(s, D_089B1C68), &p);
                    p.y += n * 32.0f;
                    Color t; t = Layout_GetPartColorNamed(s, D_089B1C68);
                    c.a = t.a;
                    if (D_08A28758 == 0) D_08A28758 = Layout_GetPartPriorityNamed(s, D_089B1C68);
                    func_08854B0C(p.x, p.y, 1.0f, 1.0f, 0.0f, c.Get(), 0, 0, tex, 0, D_08A28758, true, true);
                }
            }
            if (!hid[j] && func_0884B8E0(hand[j])) {
                if (j == 1) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A28734[n]);
                    c = func_08861938(s, 7, c.a);
                    Layout_SetPartColorNamed(s, D_08A28734[n], c);
                    Layout_SetPartNamed(s, D_08A28704[n], 0x1F40032);
                    Layout_SetPartNamed(s, D_08A2871C[n], 0x1F40019);
                } else if (j == 0) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A286EC[n]);
                    c = func_08861938(s, 7, c.a);
                    Layout_SetPartColorNamed(s, D_08A286EC[n], c);
                    Layout_SetPartNamed(s, D_08A286BC[n], 0x1F40032);
                    Layout_SetPartNamed(s, D_08A286D4[n], 0x1F40019);
                }
            } else if (!hid[j] && func_0884B8CC(hand[j])) {
                if (j == 1) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A28734[n]);
                    c = func_08861938(s, 6, c.a);
                    Layout_SetPartColorNamed(s, D_08A28734[n], c);
                    Layout_SetPartNamed(s, D_08A28704[n], 0x1F40032);
                    Layout_SetPartNamed(s, D_08A2871C[n], 0x1F40018);
                } else if (j == 0) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A286EC[n]);
                    c = func_08861938(s, 6, c.a);
                    Layout_SetPartColorNamed(s, D_08A286EC[n], c);
                    Layout_SetPartNamed(s, D_08A286BC[n], 0x1F40032);
                    Layout_SetPartNamed(s, D_08A286D4[n], 0x1F40018);
                }
            } else {
                if (j == 1) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A28734[n]);
                    if (res == 0) c = func_08861938(s, 2, c.a);
                    else if (res == 1) c = func_08861938(s, 1, c.a);
                    else if (res == 2) c = func_08861938(s, 3, c.a);
                    else c = func_08861938(s, 4, c.a);
                    Layout_SetPartColorNamed(s, D_08A28734[n], c);
                    if (hid[1]) {
                        Layout_SetPartNamed(s, D_08A28704[n], 0x1F40045);
                        Layout_SetPartNamed(s, D_08A2871C[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case 0:
                            Layout_SetPartNamed(s, D_08A28704[n], 0x1F40035);
                            Layout_SetPartNamed(s, D_08A2871C[n], 0x1F4001A);
                            break;
                        case 3:
                            Layout_SetPartNamed(s, D_08A28704[n], 0x1F4002F);
                            Layout_SetPartNamed(s, D_08A2871C[n], 0x1F40016);
                            break;
                        case 1:
                            Layout_SetPartNamed(s, D_08A28704[n], 0x1F4002E);
                            Layout_SetPartNamed(s, D_08A2871C[n], 0x1F40015);
                            break;
                        case 2:
                            Layout_SetPartNamed(s, D_08A28704[n], 0x1F40030);
                            Layout_SetPartNamed(s, D_08A2871C[n], 0x1F40017);
                            break;
                        }
                    }
                } else if (j == 0) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A286EC[n]);
                    if (res == 0) c = func_08861938(s, 1, c.a);
                    else if (res == 1) c = func_08861938(s, 2, c.a);
                    else if (res == 2) c = func_08861938(s, 3, c.a);
                    else c = func_08861938(s, 4, c.a);
                    Layout_SetPartColorNamed(s, D_08A286EC[n], c);
                    if (hid[0]) {
                        Layout_SetPartNamed(s, D_08A286BC[n], 0x1F40045);
                        Layout_SetPartNamed(s, D_08A286D4[n], 0x1F400BB);
                    } else {
                        switch (hand[j]) {
                        case 1:
                            Layout_SetPartNamed(s, D_08A286BC[n], 0x1F4002E);
                            Layout_SetPartNamed(s, D_08A286D4[n], 0x1F40015);
                            break;
                        case 3:
                            Layout_SetPartNamed(s, D_08A286BC[n], 0x1F4002F);
                            Layout_SetPartNamed(s, D_08A286D4[n], 0x1F40016);
                            break;
                        case 2:
                            Layout_SetPartNamed(s, D_08A286BC[n], 0x1F40030);
                            Layout_SetPartNamed(s, D_08A286D4[n], 0x1F40017);
                            break;
                        default:
                            Layout_SetPartNamed(s, D_08A286D4[n], 0x1F400BB);
                            break;
                        }
                    }
                }
            }
            if (IU(side, j, n) || (u && n < v->Lim())) {
                if (j == 1) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A28734[n]);
                    c = func_08861938(s, 8, c.a);
                    Layout_SetPartColorNamed(s, D_08A28734[n], c);
                    Layout_SetPartNamed(s, D_08A28704[n], mark);
                } else if (j == 0) {
                    Color c; c = Layout_GetPartColorNamed(s, D_08A286EC[n]);
                    c = func_08861938(s, 8, c.a);
                    Layout_SetPartColorNamed(s, D_08A286EC[n], c);
                    Layout_SetPartNamed(s, D_08A286BC[n], mark);
                }
            }
        }
    }
}
