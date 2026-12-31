#include "game/ref.h"
#include "game/addr.h"

struct Entry { unsigned k; REF(void) v; };
extern REF(struct Entry) D_08AF0F70; extern int D_08AF0F74, D_08AF0D34; extern unsigned D_08A2B668; extern char D_08A22400[];
extern struct Entry *func_08974394(UAddr); extern void func_08973F74(void); extern int func_089848EC(int, char *); extern struct Entry *func_08973F9C(int);
struct Obj { char p[0x14]; unsigned f14; };
static inline int find(unsigned key)
{
 int lo, hi, m, r; struct Entry *e;
 if (D_08AF0F70[0].k > key) return 0; lo = 0; hi = D_08AF0F74 - 1; r = 0; while (lo <= hi) { m = (lo + hi) / 2; e = &D_08AF0F70[m]; if (e->k < D_08A2B668 && D_08A2B668 < e[1].k) { r = m + 1; break; } if (D_08AF0F70[m].k < D_08A2B668) lo = m + 1; else hi = m - 1; } return r;
}
struct Entry *func_0897419C(struct Obj *o)
{
    int i; struct Entry *e; struct Entry *ret;
    ret = D_08AF0F70; if (ret == 0) return 0;
    if (D_08AF0F74 >= D_08AF0D34) { func_089848EC(0, D_08A22400); ret = 0; goto end; }
    for (i = 0; func_08974394(D_08A2B668) != 0; ) {
        func_08973F74();
        if (i++ > 1000) return 0;
    }
    if (D_08AF0F74 == 0) e = D_08AF0F70;
    else if (D_08AF0F70[D_08AF0F74 - 1].k < D_08A2B668) e = D_08AF0F70 + D_08AF0F74; else if (D_08AF0F70[0].k <= D_08A2B668) e = func_08973F9C(find(D_08A2B668)); else e = func_08973F9C(0);
    o->f14 = D_08A2B668; e->k = D_08A2B668; e->v = o;
    func_08973F74();
    D_08AF0F74++;
    return e; end: return 0;
}
