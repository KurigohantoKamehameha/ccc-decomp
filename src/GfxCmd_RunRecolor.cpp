struct CB { int a, b; int v; };
extern "C" int D_08B69B20;
extern "C" int GfxCmd_RunRecolor(CB* c){ D_08B69B20 = c->v; return 1; }
