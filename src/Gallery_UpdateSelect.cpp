#include "game/state_prop.h"

struct Info {
    int a, b, c, d, e, f, g;
    bool h, i;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}

    int Index() const { return a * 2 + b; }
};

struct S {
    char p[0x100];
    char state[0x14];
    Info info;
};

extern "C" {
extern const MethodValue Gallery_UpdatePrevPage_method, Gallery_UpdateNextPage_method, Gallery_UpdateView_method,
    Gallery_UpdateMovie_method, Gallery_UpdateClose_method;
bool MenuInput_IsCrossPressed(int);
bool MenuInput_IsCirclePressed(int);
bool MenuInput_IsLPressed(int);
bool MenuInput_IsRPressed(int);
bool MenuInput_SelectLeftRightRepeat(int *, int, int, int);
bool MenuInput_SelectUpDownWrap(int *, int, int);
void Gallery_SetState(void *, const MethodValue &, bool);
void Gallery_SetParam(void *, const Info *);
const char *Gallery_GetEntryPath(S *, int, int);
int Gallery_GetEntryMovie(S *, int, int);
void Se_Play(int);
}

extern "C" void Gallery_UpdateSelect(S *s)
{
    Info *cur = &s->info;
    if (MenuInput_IsCrossPressed(1)) {
        Gallery_SetState(s->state, Gallery_UpdateClose_method, false);
    } else if (MenuInput_IsCirclePressed(-1)) {
        int e = cur->e, idx = cur->Index();
        if (Gallery_GetEntryPath(s, e, idx)) {
            Se_Play(3);
            Gallery_SetState(s->state, Gallery_UpdateView_method, false);
        } else {
            int id = Gallery_GetEntryMovie(s, e, idx);
            if (id >= 0) {
                Se_Play(3);
                Info t = s->info;
                t.g = id;
                Gallery_SetParam(s->state, &t);
                Gallery_SetState(s->state, Gallery_UpdateMovie_method, false);
            } else
                Se_Play(7);
        }
    } else {
        bool ch = false;
        Info t = s->info;
        int a = t.a, b = t.b, e = t.e;
        if (MenuInput_IsLPressed(1)) {
            t.c = 0;
            t.d = 0;
            Gallery_SetState(s->state, Gallery_UpdatePrevPage_method, false);
            if (--t.e < 0)
                t.e = 5;
            Gallery_SetParam(s->state, &t);
            ch = true;
        } else if (MenuInput_IsRPressed(1)) {
            t.c = 0;
            t.d = 0;
            Gallery_SetState(s->state, Gallery_UpdateNextPage_method, false);
            if (++t.e >= 6)
                t.e = 0;
            Gallery_SetParam(s->state, &t);
            ch = true;
        } else {
            if (MenuInput_SelectLeftRightRepeat(&t.a, 2, 0, 1)) {
                if (a == 0 && t.a == 2) {
                    Gallery_SetState(s->state, Gallery_UpdatePrevPage_method, false);
                    if (--t.e < 0)
                        t.e = 5;
                    ch = true;
                } else if (a == 2 && t.a == 0) {
                    Gallery_SetState(s->state, Gallery_UpdateNextPage_method, false);
                    if (++t.e >= 6)
                        t.e = 0;
                    ch = true;
                }
                Gallery_SetParam(s->state, &t);
            }
            if (MenuInput_SelectUpDownWrap(&t.b, 1, 0))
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
