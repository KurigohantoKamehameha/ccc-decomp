#ifndef GAME_REIZYU_FUNCS_H
#define GAME_REIZYU_FUNCS_H

struct Reizyu;

extern "C" {
void Reizyu_Close(Reizyu *reizyu);
void Reizyu_Draw(Reizyu *reizyu);
void Reizyu_Dtor(Reizyu *reizyu, int f);
int Reizyu_IsDone(void);
bool Reizyu_Open(int a);
void Reizyu_Update(Reizyu *reizyu);
}

#endif
