struct Side;
extern "C" void func_08850520(Side *);
extern "C" void func_0884E748(Side *, int);
struct Side { int w[67]; Side() { func_08850520(this); } ~Side() { func_0884E748(this, 2); } };
struct Battle { char p[0x104]; Side side[2];
    Side *Ptr(int i) { Side *s = side; return s + i; }
    Side GetSide(int i) { if (i >= 0 && i < 2) return *Ptr(i); Side t; return t; } };
extern "C" Battle *Battle_Get(void);
extern "C" Side func_0884C44C(int i)
{
    Battle *b = Battle_Get();
    if (b)
        return b->GetSide(i);
    Side t;
    return t;
}
