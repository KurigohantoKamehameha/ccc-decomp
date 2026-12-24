#include "game/rng.h"
extern "C" int rand(void);
inline int Roll(int lo, int n) { Rng r; int m = n + 1; return lo + r.Next() % m; }
extern "C" int Random_Range(int a, int lo, int hi)
{
    int base = lo;
    int n = hi - lo;
    Rng r;
    int m = n + 1;
    return base + r.Next() % m;
}
