extern "C" char D_089BDAE0[1];
extern "C" int Heap_Get(int);
extern "C" int Heap_NewOrFail(int, int, int, int, void *, int);

extern "C" int MotionPak_ArrayNew(int p0)
{
    int r0 = Heap_Get(0x3);
    int r1 = Heap_NewOrFail(r0, p0, 0x24, 0x10, (&D_089BDAE0), 0x9D);
    return r1;
}
