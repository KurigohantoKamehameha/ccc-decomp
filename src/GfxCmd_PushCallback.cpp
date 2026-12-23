struct Cmd { int type; Cmd* next; int f8; };
extern "C" Cmd* GfxCmd_New(int);
extern "C" int GfxCmd_Push(Cmd*, int, int);
extern "C" int GfxCmd_PushCallback(int v, int layer, int pri){ Cmd* c = GfxCmd_New(0xC); if (!c) return 0; GfxCmd_Push(c, layer, pri); c->type = 0xD; c->f8 = v; return 1; }
