#include "game/load_screen.h"

struct H { int a; int f4; };

int Pak_PendingCount(void); void Mob_Draw(int, float, float, void *);
void LoadScreen_Draw(struct LoadScreen *o){ if (!(o->f4C & 2)) { if (!Pak_PendingCount()) return; if (!(o->f4C & 1) && o->f50 < 150) return; } Mob_Draw(((struct H *)o->f48)->f4, 0.0f, 0.0f, 0); }
