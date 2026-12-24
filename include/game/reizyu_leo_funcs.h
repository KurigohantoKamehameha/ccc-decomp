#ifndef GAME_REIZYU_LEO_FUNCS_H
#define GAME_REIZYU_LEO_FUNCS_H

struct ReizyuLeo;

extern "C" {
void ReizyuLeo_Close(ReizyuLeo *reizyuLeo);
void ReizyuLeo_Draw(ReizyuLeo *leo);
void ReizyuLeo_Dtor(ReizyuLeo *leo, int f);
int ReizyuLeo_IsDone(void);
int ReizyuLeo_LoadAssets(int param_1);
bool ReizyuLeo_Open(void);
void ReizyuLeo_Update(ReizyuLeo *leo);
}

#endif
