extern "C" int D_08A2BCA4;
extern "C" int _memalign_r(int, int, int);
extern "C" int memalign(int p0, int p1){ int r0 = _memalign_r(D_08A2BCA4, p0, p1); return r0; }
