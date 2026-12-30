#ifndef GAME_CHARA_DATA_FUNCS_H
#define GAME_CHARA_DATA_FUNCS_H

#include "game/bool.h"

typedef struct MotionPak MotionPak;
typedef struct Actor Actor;
typedef struct ActorSettings ActorSettings;
typedef struct CharacterData CharacterData;
typedef struct Model Model;

#ifdef __cplusplus
extern "C" {
#endif
CharacterData *CharaData_Find(int k);
void *CharaData_FindExact(int arg0, int arg1, int arg2);
void CharaData_Free(CharacterData *data);
void CharaData_FreeAll(void);
int CharaData_GetModel(CharacterData *data, Model *model, int path, int tagged);
int CharaData_GetModelFlags(ActorSettings *actorSettings, int arg1);
int CharaData_GetMotionPak(CharacterData *data, int i, int *out, int name, bool force, bool pooled);
unsigned int CharaData_GetScript(CharacterData *data, unsigned int *script, unsigned int path);
int CharaData_GetUvAnimPak(CharacterData *data, int *out, int name, unsigned char forceNew);
void CharaData_InitList(void);
void CharaData_ReleaseModel(CharacterData *characterData, int model);
void CharaData_ReleaseMotionPak(CharacterData *data, MotionPak *pak, int unused);
void CharaData_ReleaseUvAnimPak(CharacterData *characterData, int pak);
#ifdef __cplusplus
}
#endif

#endif
