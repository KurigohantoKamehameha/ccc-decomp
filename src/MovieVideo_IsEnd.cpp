struct S1;
struct S1 { char pad0[0x3C]; int f3C; };
extern "C" int MovieSync_GetFlags(int, void*);
extern "C" int MovieVideo_SetMode(S1*, int);
extern "C" int MovieVideo_IsEnd(S1* p0){ int l0; MovieSync_GetFlags(p0->f3C, (&l0)); if ((l0 & 0x20) == 0) { return 0; } MovieVideo_SetMode(p0, 0xFF); return 0x1; }
