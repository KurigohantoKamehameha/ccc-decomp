struct S1;
struct S1 { char pad0[0xF]; unsigned char kind; };
extern "C" S1 g_ScreenBreak;
extern "C" int ScreenBreak_DrawShards(int);
extern "C" int ScreenBreak_DrawQuads(int);
extern "C" void ScreenBreak_Draw(void){ if (!(g_ScreenBreak.kind > 0)) { if (!(g_ScreenBreak.kind < 0)) { ScreenBreak_DrawQuads(g_ScreenBreak.kind); return; } return; } if (!((g_ScreenBreak.kind < 2) == 0)) { ScreenBreak_DrawShards((g_ScreenBreak.kind < 2)); return; } return; }
