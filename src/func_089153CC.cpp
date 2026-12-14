struct A { char p[0x28]; int mode; char q[0x5D8 - 0x2C]; int alt; };
extern "C" int func_089153CC(A *a, bool raw)
{
    int m;
    if (raw) {
        m = a->mode;
    } else {
        m = a->mode == 2 ? a->alt : a->mode;
    }
    return m;
}
