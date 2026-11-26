/* 0x08971708 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern "C" char func_089714C8[];
extern "C" int func_0896F38C(int, void*);
extern "C" int criFsBinder_Unbind(int);
extern "C" void func_08971708(int p0, int p1){ int r0 = func_0896F38C(((p1 + 0) + 0), (&func_089714C8)); if (r0 <= 0) { criFsBinder_Unbind(((p0 + 0) + 0)); return; } return; }
