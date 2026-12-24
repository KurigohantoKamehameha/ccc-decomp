struct BE { int v; char pad[0x6BC]; };
struct BS { int a, b; struct BE *e; };
extern "C" void BgField_SetModelFlags(struct BS *s, int i, int v){ if (s->e) s->e[i].v = v; }
