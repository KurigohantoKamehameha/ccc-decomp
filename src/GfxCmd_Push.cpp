struct Cmd { int type; Cmd* next; int f8; };
struct Lay { int a; Cmd** tails; };
extern "C" Lay* g_GfxBackLists;
extern "C" Lay* g_GfxLists;
extern "C" int abs(int);
extern "C" int GfxCmd_Push(Cmd* c, int layer, int pri){ if (pri < 0) { int i = abs(pri); g_GfxBackLists[layer].tails[i]->next = c; c->next = 0; g_GfxBackLists[layer].tails[i] = c; } else { g_GfxLists[layer].tails[pri]->next = c; c->next = 0; g_GfxLists[layer].tails[pri] = c; } return 1; }
