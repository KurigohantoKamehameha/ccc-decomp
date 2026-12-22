struct R0 { int a, id; char b, c, d, e; };
extern "C" void func_08872688(void *);
extern "C" const R0 D_089B31D8[43];
extern "C" R0 func_088726B8(int id)
{
    R0 r;
    func_08872688(&r);
    for (unsigned int i = 0; i < 43; i++) {
        if (D_089B31D8[i].id == id) {
            r = D_089B31D8[i];
            break;
        }
    }
    return r;
}
