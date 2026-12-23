struct S1;
struct S1 { char pad0[0x60]; int f60; };
extern "C" int Shop_CanSellItem(S1* p0){ if (p0 == 0) { return 0; } return (0 < p0->f60); }
