#ifndef GAME_FIELD_SCENE_FUNCS_H
#define GAME_FIELD_SCENE_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Actor Actor;
typedef struct BattleParam BattleParam;
typedef struct Field Field;
typedef struct FieldScene FieldScene;
typedef struct Task Task;
typedef struct Scene Scene;

#ifdef __cplusplus
extern "C" {
#endif
void FieldScene_ClearFade(FieldScene *fieldScene);
void FieldScene_ClearPadToggle(FieldScene *fieldScene);
void FieldScene_Close(Addr fieldScene);
void FieldScene_CloseCurrent(int arg0, int arg1, int arg2, int arg3);
FieldScene *FieldScene_Ctor(FieldScene *fieldScene, unsigned char skipNext);
void FieldScene_Destroy(void);
void FieldScene_DestroyStub(void);
void FieldScene_Draw(Addr fieldScene);
void FieldScene_Dtor(FieldScene *fieldScene, int flags);
int FieldScene_FindPoint(FieldScene *fieldScene, char *name);
int FieldScene_GetAreaId(FieldScene *fieldScene);
unsigned int *FieldScene_GetPoint(Addr fieldScene, int index, unsigned int *out);
int FieldScene_HasNoFade(FieldScene *fieldScene);
void FieldScene_Init(Task *task);
int FieldScene_IsClosed(Addr arg0);
int FieldScene_IsOpen(void *arg0);
void FieldScene_Load(Scene *scene, int id);
void FieldScene_Open(FieldScene *fieldScene);
void FieldScene_OpenCurrent(void);
void FieldScene_ResetCamera(FieldScene *fieldScene);
unsigned int FieldScene_RunScript(FieldScene *scene, int scriptId);
void FieldScene_RunSubScript(FieldScene *fieldScene);
void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param);
void FieldScene_SetEnabled(FieldScene *fieldScene, unsigned char enabled, int skip);
void FieldScene_StartBattle(FieldScene *fieldScene, Actor *player, Actor *enemy, int flags, int isEvent, float arg5);
void FieldScene_StartFadeIn(FieldScene *fieldScene);
void FieldScene_Unload(FieldScene *fieldScene);
void FieldScene_Update(Field *field);
int FieldScene_UpdateClose(int arg0, int arg1, int arg2, int arg3);
int FieldScene_UpdateFade(FieldScene *fieldScene);
int FieldScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3);
void FieldScene_UpdatePadToggle(Field *fieldScene);
#ifdef __cplusplus
bool FieldScene_Create(unsigned char skipNext);
}
#endif

#endif
