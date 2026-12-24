#include "game/battle.h"

struct K2 { char pad[0x18]; int t; };
struct KS { int x; struct K2 *k; };

extern "C" unsigned char Battle_IsKind27LastTurn(struct Battle *s){ struct KS *a = ((struct KS *)&s->units); return a->k->t == 0x27 && s->turn == 10; }
