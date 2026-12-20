struct T;
extern "C" T *D_08A28B10;
extern "C" void *Mem_New(unsigned);
extern "C" void InfoMatPop_Ctor(T *, int, int, int);
extern "C" void InfoMatPop_OpenEx(int a, int b){ if (!D_08A28B10 && b > 0) { T *r = 0; T *p = (T *)Mem_New(0x230); if (p) { InfoMatPop_Ctor(p, a, b, 1); r = p; } D_08A28B10 = r; } }
