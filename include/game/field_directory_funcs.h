#ifndef GAME_FIELD_DIRECTORY_FUNCS_H
#define GAME_FIELD_DIRECTORY_FUNCS_H

#include "game/bool.h"

typedef struct FieldDirectory FieldDirectory;

#ifdef __cplusplus
extern "C" {
#endif
FieldDirectory *FieldDirectory_Ctor(FieldDirectory *dir);
void FieldDirectory_Dtor(FieldDirectory *fieldDirectory, int flag);
#ifdef __cplusplus
bool FieldDirectory_Find(int id, FieldDirectory *out);
}
#endif

#endif
