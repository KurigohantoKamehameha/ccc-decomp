struct R0 { int a, id; char b, c, d, e; };
extern "C" void BustTexEntry_Ctor(void *);
extern "C" const R0 D_089B31D8[43];
extern "C" R0 BustTex_FindById(int id)
{
    R0 r;
    BustTexEntry_Ctor(&r);
    for (unsigned int i = 0; i < 43; i++) {
        if (D_089B31D8[i].id == id) {
            r = D_089B31D8[i];
            break;
        }
    }
    return r;
}
