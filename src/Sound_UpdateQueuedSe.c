#include "game/funcs.h"
#include "game/protos.h"
struct O { char p[0x19C68]; int cnt; int se; unsigned char f70; char q[3]; int f74; int f78; int f7C; };
void Sound_UpdateQueuedSe(struct O *o){ if (o->cnt > 0) o->cnt--; else if (o->cnt == 0) { if (o->se >= 0) Sound_PlaySeIndex(o, o->se, o->f70, o->f74, o->f78, o->f7C); o->cnt = -1; } }
