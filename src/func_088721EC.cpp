struct S1;
struct S1 { char pad0[0x5C]; int f5C; };
extern "C" int Task_SetEnabled(S1*, int);
extern "C" int func_088721EC(S1* p0){ p0->f5C = 0; int r0 = Task_SetEnabled(p0, 0); return r0; }
