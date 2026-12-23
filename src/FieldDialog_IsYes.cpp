struct S1;
struct S1 { char pad0[0x154]; int f154; };
extern "C" int FieldDialog_IsYes(S1* p0){ if (p0->f154 != 0) { return 0; } return 0x1; }
