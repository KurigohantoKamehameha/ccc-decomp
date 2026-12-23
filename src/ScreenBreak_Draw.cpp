struct S1;
struct S1 { char pad0[0xF]; unsigned char fF; };
extern "C" S1 D_08B6C970;
extern "C" int ScreenBreak_DrawShards(int);
extern "C" int ScreenBreak_DrawQuads(int);
extern "C" void ScreenBreak_Draw(void){ if (!(D_08B6C970.fF > 0)) { if (!(D_08B6C970.fF < 0)) { ScreenBreak_DrawQuads(D_08B6C970.fF); return; } return; } if (!((D_08B6C970.fF < 2) == 0)) { ScreenBreak_DrawShards((D_08B6C970.fF < 2)); return; } return; }
