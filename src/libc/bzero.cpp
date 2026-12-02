extern "C" int memset(int, int, int);
extern "C" int bzero(int p0, int p1){ int r0 = memset(p0, 0, p1); return r0; }
