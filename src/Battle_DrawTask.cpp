#include "game/battle.h"

extern "C" void Battle_Draw(Battle *); extern "C" void Battle_EndResume(Battle *);
extern "C" void Battle_DrawTask(Battle *s){ if (s->f42C == 0 && s->f430 == 0) { Battle_Draw(s); return; } Battle_EndResume(s); }
