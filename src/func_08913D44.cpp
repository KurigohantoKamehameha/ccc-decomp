extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
struct X { char d[0x5F0]; X(int, int, int, int, int, int, int, unsigned short); };
extern "C" X *D_08A29AA8;
extern "C" int func_08913D44(int a, int b, int c, int d, int e, int f, int g, unsigned short h){ if (!D_08A29AA8) D_08A29AA8 = new X(a, b, c, d, e, f, g, h); return D_08A29AA8 != 0; }
