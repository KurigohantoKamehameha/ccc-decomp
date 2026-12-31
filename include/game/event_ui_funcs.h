#ifndef GAME_EVENT_UI_FUNCS_H
#define GAME_EVENT_UI_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct EventUI EventUI;
typedef struct EventUIParams EventUIParams;

#ifdef __cplusplus
extern "C" {
#endif
void EventUI_CallState(const void *state, void *eventUi);
void EventUI_Close(void);
void *EventUI_Ctor(EventUI *event);
void EventUI_Draw(EventUI *ui);
void EventUI_Dtor(EventUI *event, int flags);
void EventUI_Finish(EventUI *event);
Addr EventUI_Get(void);
int EventUI_GetFinished(EventUI *event);
int EventUI_GetReady(EventUI *ui);
int EventUI_IsFinished(void);
int EventUI_IsMotionDone(EventUI *event);
int EventUI_IsReady(void);
void EventUI_Open(int text, int mode);
void EventUI_PlayMotion(EventUI *event);
void EventUI_SetMotion(EventUI *event, int motion, int keepMotion);
void EventUI_SetParam(void *state, const EventUIParams *eventUIParams);
void EventUI_SetPhase(ScreenState *screenState, int phase);
void EventUI_StartClose(EventUI *event);
void EventUI_StartOpen(EventUI *event, int image, int partImage, int unused);
void EventUI_StaticInit(void);
void EventUI_Unload(EventUI *event);
void EventUI_Update(Addr eventUi);
void EventUI_UpdateClose(EventUI *event);
void EventUI_UpdateLoading(EventUI *event);
void EventUI_UpdateMain(void);
void EventUI_UpdateOpen(EventUI *s);
#ifdef __cplusplus
bool EventUI_Create(void);
bool EventUI_IsState(ScreenState *state, ScreenStateFunc method);
void EventUI_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void EventUI_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool EventUI_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
