#include "game/actor.h"

extern char D_089B0A68[1];
int Chara_GetSlot(int); int sprintf(char *, const char *, ...); int CamBank_Load(char *);
void Chara_LoadCamBank(struct Actor *o){ char buf[256]; sprintf(buf, D_089B0A68, Chara_GetSlot(o->group)); o->slots[1].w[0xFB] = CamBank_Load(buf); }
