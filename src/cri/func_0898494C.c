#include "game/ref.h"
#include "game/addr.h"

typedef void (*Callback)(Addr, Addr, Addr, Addr);
extern REF_OF(Callback) D_08AF279C;
extern int D_08AF27A0;
extern int D_08AF27A4, D_08AF27A8, D_08AF27AC;
extern void func_089874CC(void);


static inline void before(int a, int b, int c, int d)
{
    Callback second;
    Addr first = D_08AF27A0;
    if (first == 0)
        return;
    second = D_08AF279C;
    D_08AF27A0 = 0;
    D_08AF279C = 0;
    ((Callback)first)(a, b, c, d);
    D_08AF279C = second;
    D_08AF27A0 = first;
}

static inline void after(int level, int a, int b, int c, int d)
{
    if (D_08AF27A4 == 1 && level == 1)
        return;
    if (D_08AF279C != 0)
        D_08AF279C(a, b, c, d);
}

void func_0898494C(int level, int a, int b, int c, int d)
{
    func_089874CC();
    before(a, b, c, d);
    if (level == 1)
        D_08AF27AC++;
    else
        D_08AF27A8++;
    after(level, a, b, c, d);
}
