#include "game/save.h"
#include "game/dungeon_hud.h"

struct __attribute__((aligned(16))) P2 { float x, y; P2(float a, float b) : x(a), y(b) {} };
union Color { int v; unsigned char c[4]; };
struct Part { char p[0x34]; float x; char q[0x1C]; float y; char r[0x12C]; Color col; };

extern "C" Part *LayoutMob_GetPartNamed(void *, const char *); extern "C" void LayoutMob_ShowPartNamed(void *, const char *, int); extern "C" int Area_GetFloor(int); extern "C" int Number_CountDigits(int);
extern "C" const char *D_08A2940C, *D_08A29410; extern "C" GameState g_GameState; extern "C" const int D_089BBD58[10];
extern "C" void Number_DrawEx(const int *, const P2 *, const P2 *, int, int, int, int, int, int, int, int);
extern "C" void DungeonHud_DrawFloorNumber(DungeonHud *o){ Part *p = LayoutMob_GetPartNamed(o->statusMob, D_08A2940C); if (p) { LayoutMob_ShowPartNamed(o->statusMob, D_08A29410, 0); int n = g_GameState.area;
 if (n != 0x3B) { LayoutMob_ShowPartNamed(o->statusMob, D_08A29410, 1); Color c = p->col; int v; if (n == 0x70 || n == 0x6E || n == 0x49) n = 0; else n = Area_GetFloor(n);
 int d = Number_CountDigits(n); P2 size(19.0f, 19.0f); P2 pos(p->x, p->y); pos.x += size.x * 0.5f + 4.0f; int z = d < 2; Number_DrawEx(D_089BBD58, &size, &pos, n, d, 0, c.v, 0, 5, z, c.v); } } }
