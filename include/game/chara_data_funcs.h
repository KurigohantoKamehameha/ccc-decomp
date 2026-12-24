#ifndef GAME_CHARA_DATA_FUNCS_H
#define GAME_CHARA_DATA_FUNCS_H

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
int CharaData_GetModel(Actor *actor, Model *model, int arg2, int arg3);
int CharaData_GetModelFlags(ActorSettings *actorSettings, int arg1);
int CharaData_GetMotionPak(CharacterData *data, int i, int *out, int name, unsigned char flag, unsigned char pooled);
unsigned int CharaData_GetScript(CharacterData *data, unsigned int *param_2, unsigned int path);
int CharaData_GetUvAnimPak(CharacterData *data, int *out, int name, unsigned char flag);
int CharaData_InitList(int arg0, int arg1, int arg2, int arg3);
void CharaData_ReleaseModel(CharacterData *characterData, int a);
void CharaData_ReleaseMotionPak(CharacterData *characterData, int a, int arg2);
void CharaData_ReleaseUvAnimPak(CharacterData *characterData, int a);
#ifdef __cplusplus
}
#endif

#endif
