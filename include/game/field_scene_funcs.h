#ifndef GAME_FIELD_SCENE_FUNCS_H
#define GAME_FIELD_SCENE_FUNCS_H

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
void FieldScene_Close(int a);
void FieldScene_CloseCurrent(int arg0, int arg1, int arg2, int arg3);
FieldScene *FieldScene_Ctor(FieldScene *fieldScene, unsigned char k);
void FieldScene_Destroy(void);
void FieldScene_DestroyStub(void);
void FieldScene_Draw(int param_1);
void FieldScene_Dtor(FieldScene *fieldScene, int f);
int FieldScene_FindPoint(FieldScene *fieldScene, char *name);
int FieldScene_GetAreaId(FieldScene *fieldScene);
unsigned int *FieldScene_GetPoint(int param_1, int param_2, unsigned int *param_3);
int FieldScene_HasNoFade(FieldScene *fieldScene);
void FieldScene_Init(Task *task);
int FieldScene_IsClosed(int arg0);
int FieldScene_IsOpen(void *arg0);
void FieldScene_Load(Scene *s, int id);
void FieldScene_Open(FieldScene *fieldScene);
void FieldScene_OpenCurrent(void);
void FieldScene_ResetCamera(FieldScene *obj);
unsigned int FieldScene_RunScript(FieldScene *scene, int scriptId);
void FieldScene_RunSubScript(FieldScene *fieldScene);
void FieldScene_SetBattleParam(FieldScene *scene, BattleParam *param);
void FieldScene_SetEnabled(FieldScene *self, unsigned char mode, int skip);
void FieldScene_StartBattle(FieldScene *fieldScene, Actor *actor, Actor *actor2, int a3, int a4, float arg5);
void FieldScene_StartFadeIn(FieldScene *fieldScene);
void FieldScene_Unload(FieldScene *fieldScene);
void FieldScene_Update(Field *s);
int FieldScene_UpdateClose(int arg0, int arg1, int arg2, int arg3);
int FieldScene_UpdateFade(FieldScene *fieldScene);
int FieldScene_UpdateOpen(int arg0, int arg1, int arg2, int arg3);
void FieldScene_UpdatePadToggle(Field *arg0);
#ifdef __cplusplus
bool FieldScene_Create(unsigned char a);
}
#endif

#endif
