struct R0 {
    int a, id;
    char b, c, d, e;
};

extern "C" void BustTexEntry_Ctor(void *);
extern "C" const R0 g_BustTextures[43];

extern "C" R0 BustTex_FindById(int id, int arg1)
{
    R0 r;
    BustTexEntry_Ctor(&r);
    for (unsigned int i = 0; i < 43; i++) {
        if (g_BustTextures[i].id == id) {
            r = g_BustTextures[i];
            break;
        }
    }
    return r;
}
