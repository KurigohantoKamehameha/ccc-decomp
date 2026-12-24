#ifndef GAME_POEM_TASK_FUNCS_H
#define GAME_POEM_TASK_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct PoemTask PoemTask;
typedef struct ScreenStateRef ScreenStateRef;
typedef struct Vec2W Vec2W;

#ifdef __cplusplus
extern "C" {
#endif
void PoemTask_CallState(const void *f, PoemTask *poemTask);
int PoemTask_Ctor(PoemTask *poemTask);
void PoemTask_Draw(PoemTask *poemTask);
void PoemTask_Dtor(void *s, unsigned int flags);
void PoemTask_GetLightPos(Vec2W *out, char *obj);
void PoemTask_SetDone(PoemTask *poemTask);
void PoemTask_SetPhase(PoemTask *poemTask, int x);
void PoemTask_SpawnLight(PoemTask *poemTask);
int PoemTask_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
int PoemTask_Unload(PoemTask *poemTask);
void PoemTask_Update(PoemTask *poemTask);
void PoemTask_UpdateOpen(PoemTask *poemTask);
#ifdef __cplusplus
bool PoemTask_IsState(void *s, MethodPtr v);
void PoemTask_SetState(void *s, MethodPtr v, bool b);
void PoemTask_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
