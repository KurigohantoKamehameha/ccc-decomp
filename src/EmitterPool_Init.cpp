extern "C" int EmitterPool_InitList(int, int, int, int);

extern "C" int EmitterPool_Init(int a, int b, int c, int d)
{
    return EmitterPool_InitList(a, b, c, d);
}
