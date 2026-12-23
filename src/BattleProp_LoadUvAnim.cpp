struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { int f0; };
extern "C" int UvAnimData_LoadFileMode4(void*, int, int);
extern "C" int Model_SetUvAnim(int, void*);
extern "C" int BattleProp_LoadUvAnim(S1* p0, int p1){ if (p1 == 0) { return 0; } if (p0->f0 == 0) { return 0; } UvAnimData_LoadFileMode4(((char*)p0->f0 + 36), p1, p1); Model_SetUvAnim(p0->f0->f0, ((char*)p0->f0 + 36)); return 0x1; }
