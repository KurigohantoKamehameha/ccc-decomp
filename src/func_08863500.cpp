struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct A { int f0, f4, f8, fC, f10, f14, f18; V v; unsigned char b30, b31; A() { f18 = -1; f14 = -1; f0 = -1; f4 = 0; v = V(0.0f, 0.0f, 0.0f); b30 = 1; b31 = 0; f8 = 0x5E; fC = 7; f10 = 0x1007000; } };
extern "C" void func_08842A90(int, A); extern "C" void func_08849080(int, int);
extern "C" void func_08863500(int o){ A a; func_08842A90(o, a); func_08849080(o, 6); }
