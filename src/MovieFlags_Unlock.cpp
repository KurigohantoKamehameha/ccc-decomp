struct S1;
struct S1 { int f0; };
extern "C" int sceKernelUnlockMutex(int, int);
extern "C" int MovieFlags_Unlock(S1* p0){ int ret = 0x0; if (!(p0->f0 <= 0)) { sceKernelUnlockMutex(p0->f0, 0x1); } return ret; }
