extern "C" {
#include "game/save.h"
typedef struct { int f0, f4; } R;
typedef struct { char p[0x80]; R *f80; } Model;
typedef struct { char p[0xD0]; char a[0x40], b[0x40], c[0x40]; char q[0xEC]; int f27C; } S;
extern void func_08811434(S *);
extern int func_088FCAD0(Model *, int);
extern void *func_088FC894(Model *, int);
extern void *memcpy(void *, const void *, unsigned int);
extern int func_08811704(S *);
extern void func_088113F0(S *);
extern void func_08811574(S *, Model *);
extern void func_088115E0(S *, Model *);
extern void func_088115E8(S *, Model *);
void func_088108B4(S *s, Model *m)
{
    func_08811434(s);
    if (m) {
        void *a, *b, *c;
        if (m->f80)
            s->f27C = m->f80->f4;
        a = func_088FC894(m, func_088FCAD0(m, 4));
        b = func_088FC894(m, func_088FCAD0(m, 2));
        c = func_088FC894(m, func_088FCAD0(m, 3));
        if (a && b && c) {
            memcpy(s->a, a, 0x40);
            memcpy(s->b, b, 0x40);
            memcpy(s->c, c, 0x40);
        }
    }
    if (!(g_GameState.flags & 8)) {
        if (!func_08811704(s))
            func_088113F0(s);
        else
            func_08811574(s, m);
    } else {
        func_088115E0(s, m);
        func_088115E8(s, m);
    }
}
}
