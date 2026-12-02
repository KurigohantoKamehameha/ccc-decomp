struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" int Layout_Release(void*);
extern "C" int func_088740F8(S1* p0){ int r0 = Layout_Release(((char*)p0 + 16)); p0->f100 = 0; return r0; }
