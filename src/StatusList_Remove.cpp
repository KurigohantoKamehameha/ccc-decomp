extern "C" int g_StatusPool;
extern "C" int DList_Remove(int);
extern "C" int FixedPool_Return(int, int);

extern "C" int StatusList_Remove(int p0)
{
    DList_Remove((p0 + 20));
    int r1 = FixedPool_Return(g_StatusPool, p0);
    return r1;
}
