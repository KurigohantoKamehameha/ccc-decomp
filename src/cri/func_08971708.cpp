extern "C" int func_089714C8(struct Binder *binder);
extern "C" int func_0896F38C(int, void*);
extern "C" int criFsBinder_Unbind(int);
extern "C" void func_08971708(int p0, int p1){ int r0 = func_0896F38C(((p1 + 0) + 0), (void *)func_089714C8); if (r0 <= 0) { criFsBinder_Unbind(((p0 + 0) + 0)); return; } return; }
