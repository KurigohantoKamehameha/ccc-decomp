struct Act { char pad0[0x1B90]; int f1B90; char pad1B94[0x6C]; };
struct Unit { Act *f0; int f4; Unit *f8; char p0C[0xC]; int f18; Unit *Sub() const { return f8; } };
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };
struct S { char pad0[0x54]; int f54; char pad58[0x90]; int fE8; char padEC[0x8]; Ls fF4; char pad104[0x224]; int f328; char pad32C[0xD8]; int f404; char pad408[0x38]; };
struct W4 { int v; };
struct Bt { char pad0[0xA8]; W4 fA8; char padAC[0x4]; };
extern "C" { float func_08826FE4(Act *); int Chara_GetKind(Act *); unsigned char func_0884BDB4(void); int rand(void); void Battle_PlayVoice(S *, int, int); int func_0884C23C(void); int func_0884BC48(int); int func_0884C1AC(void); int func_0884C048(int); int func_08822230(Act *, Act *); Bt *Battle_Get(void); int Flag_Get(int); void Sound_PlayVoice(void *, int, int, int, int, int); int func_08821E40(int); int func_08834964(S *, int, int, int); void func_08849554(Unit *, int, int); extern void *g_Sound; }
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int Is4(int id) { if (id == 0x11 || id == 0x12 || id == 0x13 || id == 0x14) return 1; return 0; }
inline unsigned char Is5(int id) { int r = 0; if (id == 0x11 || id == 0x12 || id == 0x13 || id == 0x14 || id == 0x26) r = 1; return r; }
inline int Lv(int r, const unsigned char &w) { return r < 3 ? 0xF : w ? 0xE : 0xF; }
extern "C" void func_08835A14(S *s)
{
    int ids[2], x[2];
    unsigned char low[2];
    int kd[2];
    int v = -1;
    Unit *who = 0;
    Ls &l = s->fF4;
    int arg = 0;
    for (int i = 0; i < 2; i++) {
        ids[i] = -1;
        x[i] = -1;
        low[i] = 0;
        kd[i] = -1;
        Unit *u = l.At(i);
        if (u) {
            ids[i] = u->f18;
            x[i] = u->f0->f1B90;
            low[i] = func_08826FE4(u->f0) >= 50.0f;
            kd[i] = Chara_GetKind(u->f0);
        }
    }
    unsigned char pl = Is5(ids[0]);
    unsigned char bd = func_0884BDB4();
    bool has = l.u[1]->f8 != 0;
    int half = 0;
    Rn g;
    if (!pl)
        return;
    if (!s->fE8) {
        Battle_PlayVoice(s, 0, 0);
        if (s->f404 != -1)
            return;
    }
    if (x[1] == 0x6E && !s->fE8)
        half = g.Next() % 2 == 0;
    char z = 0;
    if (x[1] == 0xFB && !s->fE8) {
        who = l.u[0];
        v = 0x2F;
    } else if (x[1] == 0x43 && !s->fE8) {
        who = l.u[0];
        v = 0x30;
    } else if ((x[1] == 0xF8 || x[1] == 0xFA) && !s->fE8) {
        who = l.u[0];
        v = 0x31;
    } else if (x[1] == 0xC2 && !s->fE8 && l.u[1]->Sub()) {
        who = l.u[1]->Sub();
        v = 0x34;
    } else if (half) {
        who = l.u[0];
        v = 0x33;
    } else if (func_0884C23C()) {
        who = l.u[1];
        v = 0x20;
    } else if (func_0884BC48(1)) {
        who = l.u[1];
        v = 0x1F;
        s->f328 |= 0x10;
    } else if (func_0884C1AC() && !(s->f328 & 4)) {
        who = l.u[0];
        v = 0x10;
        s->f328 |= 4;
    } else if (func_0884C048(0) && !(s->f328 & 8)) {
        who = l.u[0];
        v = 0x11;
        s->f328 |= 8;
    } else if (!s->fE8) {
        if (g.Next() % 3 != 0) {
            Unit *u = l.u[0];
            int vo = -1;
            int k = 0;
            if (u)
                k = func_08822230(u->f0, l.u[1]->f0);
            Bt *b = Battle_Get();
            int mode = 0;
            if (b) {
                W4 *p = &b->fA8;
                mode = p->v;
            }
            if (u) {
                if (Is4(u->f18) && Flag_Get(0x41))
                    vo = -1;
                else if (ids[0] == 0x11) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x2E31;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x2E33;
                        if (bd)
                            r = 0x2E32;
                        vo = r;
                    } else {
                        int e[2], a[2], b[3];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                            e[0] = 0x2E34;
                            n = 1;
                        } else if (mode == 2) {
                            e[0] = 0x2E35;
                            n = 1;
                        } else if (mode == 3) {
                            e[0] = 0x2E36;
                            n = 1;
                        } else if (mode == 4) {
                            e[0] = 0x2E37;
                            e[1] = 0x2E38;
                            n = 2;
                        }
                        if (bd) {
                            a[0] = 0x2E2C;
                            a[1] = 0x2E2D;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x2E2E;
                            b[1] = 0x2E2F;
                            b[2] = 0x2E30;
                            int i = g.Next() % (n + 3);
                            int r;
                            if (i >= 3) {
                                i -= 3;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                } else if (ids[0] == 0x12) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x2F13;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x2F15;
                        if (bd)
                            r = 0x2F14;
                        vo = r;
                    } else {
                        int e[2], a[2], b[3];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                            e[0] = 0x2F16;
                            n = 1;
                        } else if (mode == 2) {
                            e[0] = 0x2F17;
                            n = 1;
                        } else if (mode == 3) {
                            e[0] = 0x2F18;
                            n = 1;
                        } else if (mode == 4) {
                            e[0] = 0x2F19;
                            n = 1;
                        }
                        if (bd) {
                            a[0] = 0x2F0E;
                            a[1] = 0x2F0F;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x2F10;
                            b[1] = 0x2F11;
                            b[2] = 0x2F12;
                            int i = g.Next() % (n + 3);
                            int r;
                            if (i >= 3) {
                                i -= 3;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                } else if (ids[0] == 0x13) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x2FEB;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x2FED;
                        if (bd)
                            r = 0x2FEC;
                        vo = r;
                    } else {
                        int e[2], a[4], b[4];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                            e[0] = 0x2FEE;
                            n = 1;
                        } else if (mode == 2) {
                            e[0] = 0x2FEF;
                            e[1] = 0x2FF0;
                            n = 2;
                        } else if (mode == 3) {
                            e[0] = 0x2FF1;
                            n = 1;
                        } else if (mode == 4) {
                            e[0] = 0x2FF2;
                            e[1] = 0x2FF3;
                            n = 2;
                        }
                        if (bd) {
                            a[0] = 0x2FE3;
                            a[1] = 0x2FE4;
                            a[2] = 0x2FE7;
                            a[3] = 0x2FE8;
                            int i = g.Next() % (n + 4);
                            int r;
                            if (i >= 4) {
                                i -= 4;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x2FE7;
                            b[1] = 0x2FE8;
                            b[2] = 0x2FE9;
                            b[3] = 0x2FEA;
                            int i = g.Next() % (n + 4);
                            int r;
                            if (i >= 4) {
                                i -= 4;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                } else if (ids[0] == 0x14) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x3087;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x3089;
                        if (bd)
                            r = 0x3088;
                        vo = r;
                    } else {
                        int e[2], a[2], b[2];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                        } else if (mode == 2) {
                            e[0] = 0x308A;
                            n = 1;
                        } else if (mode == 3) {
                            e[0] = 0x308B;
                            e[1] = 0x308C;
                            n = 2;
                        } else if (mode == 4) {
                            e[0] = 0x308D;
                            e[1] = 0x308E;
                            n = 2;
                        }
                        if (bd) {
                            a[0] = 0x3083;
                            a[1] = 0x3084;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x3085;
                            b[1] = 0x3086;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                }
            }
            if (vo != -1) {
                Sound_PlayVoice(g_Sound, vo, 1, z, 0, 0x7F);
            }
        }
        return;
    } else if (kd[1] == 1 && !func_08821E40(ids[1])) {
        int w = -1;
        if (8 & s->f54) {
            if (low[1] && !(s->f328 & 1)) {
                w = 0;
                s->f328 |= 1;
            } else if (!low[1] && !(s->f328 & 2)) {
                w = 1;
                s->f328 |= 2;
                arg = 0;
            }
        }
        if (w != -1) {
            who = l.u[1];
            if (w == 0)
                v = 0x1D;
            else if (w == 1)
                v = 0x1E;
        } else if (g.Next() % 2 == 0) {
            who = l.u[0];
            v = Lv(func_08834964(s, 1, 3, 1), low[0]);
        } else {
            v = low[1] ? 0xE : 0xF;
            if (has) {
                if ((g.Next() % 2) == 0)
                    who = l.u[1];
                else
                    who = l.u[1]->f8;
            } else
                who = l.u[1];
        }
    } else {
        int self = 1;
        if (ids[1] == 0x65 && has) {
            if (g.Next() % 2 == 0)
                self = 1;
            else {
                self = 0;
                int t = 0xF;
                if (low[1])
                    t = 0xE;
                Unit *h = l.u[1];
                who = h->f8;
                v = t;
            }
        }
        if (self) {
            who = l.u[0];
            v = low[0] ? 0xE : 0xF;
        }
    }
    if (who && v != -1) {
        if (Is4(who->f18) && Flag_Get(0x41))
            return;
        func_08849554(who, v, arg);
    }
}
