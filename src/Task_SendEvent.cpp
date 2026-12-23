#include "game/stl.h"
struct E { unsigned char f0, f1; int v; };
struct B2 { unsigned char a, b; };
struct S { int a; List<S *> l; List<S *>::iterator i1, i2; int f10; B2 f14[8]; E e[2]; unsigned char f34, f35; char p36[0xE]; virtual ~S(); virtual void v1(); virtual void v2(); virtual void v3(int); virtual void v4(int); };
extern "C" void Task_SendEvent(S *s, int n)
{
    s->v3(n);
    if (s->l.size()) {
        List<S *>::iterator &cur = s->i2;
        cur = s->l.begin();
        while (cur != s->l.end()) {
            List<S *>::iterator it = cur;
            (*cur)->v4(n);
            if (!s->l.size()) break;
            if (cur == s->l.end()) break;
            if (cur == it) ++cur;
        }
        cur = s->l.end();
    }
}
