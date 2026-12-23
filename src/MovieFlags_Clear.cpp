struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int MovieFlags_Lock();
extern "C" int MovieFlags_Unlock(S1*);
extern "C" int MovieFlags_Clear(S1* p0){ int ret = 0x0; MovieFlags_Lock(); p0->f4 = 0; MovieFlags_Unlock(p0); return ret; }
