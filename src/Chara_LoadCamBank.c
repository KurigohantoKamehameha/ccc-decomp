#include "game/actor.h"

extern char D_089B0A68[1];
int Chara_GetSlot(int); int sprintf(char *, const char *, ...); int func_088F2840(char *);
void Chara_LoadCamBank(struct Actor *o){ char buf[256]; sprintf(buf, D_089B0A68, Chara_GetSlot(o->group)); o->f12EC = func_088F2840(buf); }
