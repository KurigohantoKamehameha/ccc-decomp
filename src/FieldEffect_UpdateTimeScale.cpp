struct S1;
struct S2;
struct S1 { float value; };
struct S2 { char pad0[0x104]; float timeScale; };
extern "C" int FieldEffect_UpdateTimeScale(S2* p0, S1* p1){ p0->timeScale = p1->value; return 0x1; }
