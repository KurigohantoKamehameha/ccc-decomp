#include "game/binder.h"
#include "game/binder_funcs.h"

extern "C" {
int func_089717E4(int, int *);
int func_08973B44(int, int *);
int func_08971000(int, int *);

int Binder_CheckLoader(void)
{
    Binder *s = Binder_Get();
    int r = 0;
    int v;
    int st;
    int busy;
    s->errorKind = 0;
    func_089717E4(s->bindId, &st);
    if (st == 6)
        s->errorKind = 2;
    else if (s->bindState == 2) {
        func_08973B44(s->bindId, &busy);
        if (busy == 0) {
            func_08971000(s->bindId, &v);
            switch (v) {
            case 0:
                s->errorKind = 1;
                break;
            case 1:
                s->errorKind = 1;
                break;
            case 2:
            case 3:
                s->errorKind = 2;
                break;
            }
        }
    }
    if (s->errorKind)
        r = 1;
    return r;
}
}
