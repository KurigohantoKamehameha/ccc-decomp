extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};
struct S { char p[0x8F0]; int busy; };
extern "C" int func_0880B1D0(S *s)
{
    if (!s->busy) {
        Random r;
        if (r.Next() % 10 < 2)
            return 1;
    }
    return 0;
}
