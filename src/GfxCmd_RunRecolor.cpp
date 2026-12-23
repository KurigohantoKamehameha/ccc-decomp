struct CB { int a, b; int v; };
extern "C" int g_RecolorColor;
extern "C" int GfxCmd_RunRecolor(CB* c){ g_RecolorColor = c->v; return 1; }
