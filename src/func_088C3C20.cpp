struct T;
extern "C" T *D_08A29428;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088C3E34(T *, int);
extern "C" bool func_088C3C20(int a){ if (!D_08A29428 && a >= 0 && a < 0x19) { T *r = 0; T *p = (T *)func_088E1994(0x100); if (p) { func_088C3E34(p, a); r = p; } D_08A29428 = r; } return D_08A29428 != 0; }
