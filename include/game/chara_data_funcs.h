#ifndef GAME_CHARA_DATA_FUNCS_H
#define GAME_CHARA_DATA_FUNCS_H

struct Actor;
struct ActorSettings;
struct CharacterData;
struct Model;

extern "C" {
CharacterData *CharaData_Find(int);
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
}

#endif
