struct S1;

struct S1 {
    int props[1];
};

extern "C" S1 *g_PropModels;

extern "C" int PropTable_Get(int p0)
{
    if (g_PropModels == 0) {
        return 0;
    }
    return g_PropModels->props[p0];
}
