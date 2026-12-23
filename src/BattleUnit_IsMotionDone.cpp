struct S1;
struct S1 { int f0; };
extern "C" int Model_IsMotionDone(void*);
extern "C" int BattleUnit_IsMotionDone(S1* p0){ int ret = 0x1; if (!(p0->f0 == 0)) { int r0 = Model_IsMotionDone(((char*)p0->f0 + 1008)); ret = r0; } return ret; }
