#include "game/stl.h"
struct S;

struct E8 {
    int a;
    int b;
};

struct B2 {
    unsigned char a;
    bool b;
};

struct T {
    char p0[0x10];
    S *parent;
    char p14[0x14];
    E8 e[2];
};

struct S {
    int a;
    List<T *> l;
    List<T *>::iterator i1, i2;
    int parent;
    B2 flags[8];
    int p24;
    E8 e[2];
};

extern "C" void Task_UpdatePriorityMask(S *, int, unsigned char);

extern "C" void Task_AddChild(S *s, T *backlog)
{
    int i, j;
    s->l.push_back(backlog);
    s->i1 = s->l.end();
    s->i2 = s->l.end();
    backlog->parent = s;
    for (i = 0; i < 2; i++) {
        backlog->e[i].a = s->e[i].a;
        for (j = 0; j < 8; j++) {
            s->flags[j].b = s->flags[j].b | (j == backlog->e[i].a);
            Task_UpdatePriorityMask(s, j, s->flags[j].b);
        }
    }
}
