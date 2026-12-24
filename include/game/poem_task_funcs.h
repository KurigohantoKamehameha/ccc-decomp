#ifndef GAME_POEM_TASK_FUNCS_H
#define GAME_POEM_TASK_FUNCS_H

struct MethodPtr;
struct PoemTask;
struct ScreenStateRef;
struct Vec2W;

extern "C" {
void PoemTask_CallState(const void *f, PoemTask *poemTask);
int PoemTask_Ctor(PoemTask *poemTask);
void PoemTask_Draw(PoemTask *poemTask);
void PoemTask_Dtor(void *s, unsigned int flags);
void PoemTask_GetLightPos(Vec2W *out, char *obj);
void PoemTask_SetDone(PoemTask *poemTask);
void PoemTask_SetPhase(PoemTask *poemTask, int x);
void PoemTask_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
void PoemTask_SpawnLight(PoemTask *poemTask);
int PoemTask_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
int PoemTask_Unload(PoemTask *poemTask);
void PoemTask_Update(PoemTask *poemTask);
void PoemTask_UpdateOpen(PoemTask *poemTask);
}

#endif
