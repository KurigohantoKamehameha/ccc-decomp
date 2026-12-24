#ifndef GAME_ATRAC_FUNCS_H
#define GAME_ATRAC_FUNCS_H

struct Atrac;

extern "C" {
void Atrac_AddData(Atrac *o);
void Atrac_Close(Atrac *a);
void Atrac_CloseFile(Atrac *atrac);
int Atrac_Decode(int size, Atrac *s);
void Atrac_GetStreamInfo(Atrac *o);
int Atrac_Open(Atrac *a, int arg1);
int Atrac_Rewind(Atrac *o, int u, int id, int sample);
}

#endif
