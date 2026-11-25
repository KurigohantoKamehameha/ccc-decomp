/* 0x088E5D8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * func_088E48E4(handle, 0, &x, &y). */
struct K { int a; void* h; char pad[0x38]; int x[16]; int y[16]; };
extern "C" void func_088E48E4(void*, int, int*, int*);
extern "C" void func_088E5D8C(K* k){ func_088E48E4(k->h, 0, k->x, k->y); }
