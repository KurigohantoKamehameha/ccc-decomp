struct PMF { int off; void *fn; };
struct Info { int a, b, c, d, e, f, g; bool h, i; Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}
    int Index() const { return a * 2 + b; } };
struct S { char p[0x100]; char state[0x14]; Info info; };
extern "C" {
extern const PMF D_089B5360, D_089B5368, D_089B5370, D_089B5378, D_089B5380;
bool func_088BB250(int);
bool func_088BB204(int);
bool func_088BB4C0(int);
bool func_088BB508(int);
bool func_088BAE00(int *, int, int, int);
bool func_088BAF50(int *, int, int);
void Gallery_SetState(void *, const PMF &, bool);
void Gallery_SetParam(void *, const Info *);
const char *func_0887A238(S *, int, int);
int func_0887A1D8(S *, int, int);
void Se_Play(int);
}
extern "C" void func_0887A3B8(S *s)
{
    Info *cur = &s->info;
    if (func_088BB250(1)) {
        Gallery_SetState(s->state, D_089B5380, false);
    } else if (func_088BB204(-1)) {
        int e = cur->e, idx = cur->Index();
        if (func_0887A238(s, e, idx)) {
            Se_Play(3);
            Gallery_SetState(s->state, D_089B5370, false);
        } else {
            int id = func_0887A1D8(s, e, idx);
            if (id >= 0) {
                Se_Play(3);
                Info t = s->info;
                t.g = id;
                Gallery_SetParam(s->state, &t);
                Gallery_SetState(s->state, D_089B5378, false);
            } else
                Se_Play(7);
        }
    } else {
        bool ch = false;
        Info t = s->info;
        int a = t.a, b = t.b, e = t.e;
        if (func_088BB4C0(1)) {
            t.c = 0;
            t.d = 0;
            Gallery_SetState(s->state, D_089B5360, false);
            if (--t.e < 0)
                t.e = 5;
            Gallery_SetParam(s->state, &t);
            ch = true;
        } else if (func_088BB508(1)) {
            t.c = 0;
            t.d = 0;
            Gallery_SetState(s->state, D_089B5368, false);
            if (++t.e >= 6)
                t.e = 0;
            Gallery_SetParam(s->state, &t);
            ch = true;
        } else {
            if (func_088BAE00(&t.a, 2, 0, 1)) {
                if (a == 0 && t.a == 2) {
                    Gallery_SetState(s->state, D_089B5360, false);
                    if (--t.e < 0)
                        t.e = 5;
                    ch = true;
                } else if (a == 2 && t.a == 0) {
                    Gallery_SetState(s->state, D_089B5368, false);
                    if (++t.e >= 6)
                        t.e = 0;
                    ch = true;
                }
                Gallery_SetParam(s->state, &t);
            }
            if (func_088BAF50(&t.b, 1, 0))
                Gallery_SetParam(s->state, &t);
        }
        if (ch) {
            Info n = s->info;
            n.c = n.a;
            n.d = n.b;
            n.f = n.e;
            n.a = a;
            n.b = b;
            n.e = e;
            Gallery_SetParam(s->state, &n);
        }
    }
}
