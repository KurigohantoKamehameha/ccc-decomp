struct S1;
struct S1 { char pad0[0xA18]; unsigned char fA18; };
extern "C" char D_089A826C[];
extern "C" int Model_ShowShape(void*, void*, int);
extern "C" void Actor_SetHiShape(S1* p0, int p1){ p0->fA18 = ((unsigned int)(p1 ^ 0x1) < 1); if (!(p0->fA18 == 0)) { Model_ShowShape(((char*)p0 + 1008), (&D_089A826C), 0); } return; }
