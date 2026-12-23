extern "C" char D_089BE4A0[1];
extern "C" int Heap_Get(int);
extern "C" int Heap_NewOrFail(int, int, int, int, void*, int);
extern "C" int func_089A4FF0(int p0){ int r0 = Heap_Get(0x3); int r1 = Heap_NewOrFail(r0, p0, 0x25, 0x10, (&D_089BE4A0), 0x9D); return r1; }
