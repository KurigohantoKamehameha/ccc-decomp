#include "game/chara_param_funcs.h"
#include "game/master_param_funcs.h"
#include "game/servant_param_funcs.h"

typedef struct S {
    short f0;
    short level;
} S;

struct H {
    S *p;
    int v;

    H(S *s)
    {
        v = -1;
        p = s;
    }
};

extern "C" void CharaParam_SetLevel(int level, int b, S *s)
{
    ServantParam_SetLevel(level, (ServantParam *)b);
    if (s) {
        s->level = level;
        H h(s);

        h.v = CharaParam_FindIndex(s->f0);
        MasterParam_CalcMaxMp((State *)&h, 0);
    }
}
