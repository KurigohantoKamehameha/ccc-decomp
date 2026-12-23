struct S1;
struct S1 { char pad0[0x8FC]; int f8FC; };
extern "C" int EquipMenu_IsSecondListSelected(S1* p0){ if ((p0->f8FC < 9) != 0) { return 0; } if ((p0->f8FC < 14) == 0) { return 0; } return 0x1; }
