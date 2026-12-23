struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" int PopupDialog_IsOpen(S1* p0){  return (p0->f100 != 0); }
