struct S1;
struct S2;
struct S1 { char pad0[0x24]; S2* f24; };
struct S2 { char pad0[0x10]; int f10; };
extern "C" void TextTask_SetWrap(S1* p0, int p1){ if (p0->f24 != 0) { p0->f24->f10 = p1; } else {  } return; }
