#include "game/funcs.h"
#include "game/protos.h"
#include "game/sound.h"
void Sound_UpdateQueuedSe(struct Sound *o){ if (o->f19C68 > 0) o->f19C68--; else if (o->f19C68 == 0) { if (o->f19C6C >= 0) Sound_PlaySeIndex(o, o->f19C6C, o->f19C70, o->f19C74, o->f19C78, o->f19C7C); o->f19C68 = -1; } }
