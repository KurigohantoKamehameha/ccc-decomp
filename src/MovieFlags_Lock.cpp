struct S1;
struct S1 { int f0; };
extern "C" int sceKernelLockMutex(int, int, int);
extern "C" int MovieFlags_Lock(S1* p0){ int ret = 0x0; if (!(p0->f0 <= 0)) { sceKernelLockMutex(p0->f0, 0x1, 0); } return ret; }
