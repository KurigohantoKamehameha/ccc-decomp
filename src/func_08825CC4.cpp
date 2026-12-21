extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
    int Next(int n) { int m = n + 1; return Next() % m; }
    int Next(int lo, int hi) { int n = hi - lo; int m = n + 1; return lo + Next() % m; }
};
inline int Roll(int lo, int n) { Random r; int m = n + 1; return lo + r.Next() % m; }
extern "C" int func_08825CC4(int a, int lo, int hi)
{
    int base = lo;
    int n = hi - lo;
    Random r;
    int m = n + 1;
    return base + r.Next() % m;
}
