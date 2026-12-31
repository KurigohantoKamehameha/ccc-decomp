#ifndef GAME_POEM_TASK_FUNCS_H
#define GAME_POEM_TASK_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct PoemTask PoemTask;
typedef struct Vec2W Vec2W;

#ifdef __cplusplus
extern "C" {
#endif
void PoemTask_CallState(const void *state, PoemTask *poemTask);
Addr PoemTask_Ctor(PoemTask *poemTask);
void PoemTask_Draw(PoemTask *poemTask);
void PoemTask_Dtor(PoemTask *s, unsigned int flags);
Vec2W PoemTask_GetLightPos(char *poemTask);
void PoemTask_SetDone(PoemTask *poemTask);
void PoemTask_SetPhase(PoemTask *poemTask, int phase);
void PoemTask_SpawnLight(PoemTask *poemTask);
void PoemTask_Unload(PoemTask *poemTask);
void PoemTask_Update(PoemTask *poemTask);
void PoemTask_UpdateOpen(PoemTask *poemTask);
#ifdef __cplusplus
bool PoemTask_IsState(ScreenState *state, ScreenStateFunc method);
void PoemTask_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void PoemTask_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool PoemTask_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
