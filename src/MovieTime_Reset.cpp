struct S1;
struct S1 { char pad0[0x1C]; int f1C; };
extern "C" int MovieTime_ClearRing();
extern "C" int MovieTime_Reset(S1* p0){ p0->f1C = 0; MovieTime_ClearRing(); return 0; }
