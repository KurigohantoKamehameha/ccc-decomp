#ifndef GAME_ATRAC_FUNCS_H
#define GAME_ATRAC_FUNCS_H

#include "game/addr.h"

typedef struct Atrac Atrac;

#ifdef __cplusplus
extern "C" {
#endif
void Atrac_AddData(Atrac *atrac);
void Atrac_Close(Atrac *atrac);
void Atrac_CloseFile(Atrac *atrac);
int Atrac_Decode(int size, Atrac *atrac);
void Atrac_GetStreamInfo(Atrac *atrac);
int Atrac_Open(Atrac *atrac, int arg1);
int Atrac_Rewind(Atrac *atrac, Addr u, int id, int sample);
#ifdef __cplusplus
}
#endif

#endif
