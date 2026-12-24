#include "game/actor.h"

extern char s_chr_s_cam_bnk[1];
int Chara_GetSlot(int); int sprintf(char *, const char *, ...); int CamBank_Load(char *);
void Chara_LoadCamBank(struct Actor *actor)
{
    char buf[256];
    sprintf(buf, s_chr_s_cam_bnk, Chara_GetSlot(actor->group));
    actor->slots[1].w[0xFB] = CamBank_Load(buf);
}
