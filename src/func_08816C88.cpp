/* 0x08816C88 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A282E0; extern "C" void *func_088E1994(unsigned);
extern "C" void func_0893AE10(T *); extern "C" void func_0893B054(T *, const char *); extern "C" void func_0890F160(T *, int);
extern "C" char D_089AEF20[1], D_089AEF34[1], D_089AEF4C[1], D_08B64980[1], D_08B64BB0[1], D_08B64968[1];
extern "C" void func_088FB358(void *, const char *, int, int); extern "C" void func_088E418C(void *);
extern "C" void func_08816C88(void){ if (!D_08A282E0) { T *r = 0; T *p = (T *)func_088E1994(0x140); if (p) { func_0893AE10(p); r = p; } D_08A282E0 = r; func_0893B054(r, D_089AEF20); func_0890F160(D_08A282E0, 5); func_088FB358(D_08B64980, D_089AEF34, 0, 0); func_088FB358(D_08B64BB0, D_089AEF4C, 0, 0); func_088E418C(D_08B64968); } }
