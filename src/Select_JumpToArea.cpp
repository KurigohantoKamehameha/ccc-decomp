extern "C" int Select_GetSelectedAreaId();
extern "C" int Select_GetEntryPoint(int);
extern "C" int func_089685D0(int, int);
extern "C" int Select_JumpToArea(int p0){ int r0 = Select_GetSelectedAreaId(); int r1 = Select_GetEntryPoint(p0); int r2 = func_089685D0(r0, r1); return r2; }
