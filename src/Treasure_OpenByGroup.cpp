struct S1;
struct S2;
struct S1 { char pad0[0x4]; S2* shape; };
struct S2 { char pad0[0x28]; int id; };
extern "C" S1* AreaShape_FindByGroup(int);
extern "C" int Treasure_Open(int, int);
extern "C" int Treasure_OpenByGroup(int p0, int p1){ S1* r0 = AreaShape_FindByGroup(p1); if (r0 == 0) { return 0; } int r1 = Treasure_Open(p0, (((r0->shape->id & 0xFFFF) << 16) >> 16)); return r1; }
