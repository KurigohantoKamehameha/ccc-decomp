extern "C" int Layout_FindPart(int);
extern "C" int func_088B71E4(int, int, int);
extern "C" int func_088B7218(int p0, int p1, int p2){ int r0 = Layout_FindPart(p0); if (r0 < 0) { return 0; } int r1 = func_088B71E4(p0, r0, p2); return r1; }
