struct S1;
struct S1 { char pad0[0xF]; unsigned char fF; };
extern "C" S1 D_08B6C970;
extern "C" int ScreenBreak_BuildShardMatrices(int);
extern "C" int ScreenBreak_BuildQuadMatrices(int);
extern "C" void ScreenBreak_UpdateMatrices(void){ if (!(D_08B6C970.fF > 0)) { if (!(D_08B6C970.fF < 0)) { ScreenBreak_BuildQuadMatrices(D_08B6C970.fF); return; } return; } if (!((D_08B6C970.fF < 2) == 0)) { ScreenBreak_BuildShardMatrices((D_08B6C970.fF < 2)); return; } return; }
