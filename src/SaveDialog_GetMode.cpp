struct A { char p[0x28]; int mode; char q[0x5D8 - 0x2C]; int alt; };
extern "C" int SaveDialog_GetMode(A *a, bool raw)
{
    int m;
    if (raw) {
        m = a->mode;
    } else {
        m = a->mode == 2 ? a->alt : a->mode;
    }
    return m;
}
