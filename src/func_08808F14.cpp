struct S1;
struct S1 { char pad0[0x5D4]; int f5D4; };
extern "C" int CharaRotationList_Clear(void*);
extern "C" int func_08808F14(S1* p0){ p0->f5D4 = 0; int r0 = CharaRotationList_Clear(((char*)p0 + 1568)); return r0; }
