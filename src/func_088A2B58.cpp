struct S1;
struct S1 { char pad0[0x100]; int f100; int f104; };
extern "C" int func_0898D2BC(S1*, int, int);
extern "C" void* func_088A2B58(S1* p0){ p0->f100 = -1; p0->f104 = 0; func_0898D2BC(p0, 0, 0x80); func_0898D2BC((S1*)((char*)p0 + 128), 0, 0x80); return p0; }
