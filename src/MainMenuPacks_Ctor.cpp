struct S1;
struct S1 { char pad0[0x200]; int f200; int f204; int f208; };
extern "C" int memset(S1*, int, int);
extern "C" void* MainMenuPacks_Ctor(S1* p0){ p0->f200 = -1; p0->f204 = -1; p0->f208 = 0; memset(p0, 0, 0x80); memset((S1*)((char*)p0 + 128), 0, 0x80); memset((S1*)((char*)p0 + 256), 0, 0x80); memset((S1*)((char*)p0 + 384), 0, 0x80); return p0; }
