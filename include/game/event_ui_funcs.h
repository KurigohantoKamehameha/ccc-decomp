#ifndef GAME_EVENT_UI_FUNCS_H
#define GAME_EVENT_UI_FUNCS_H

typedef struct EventUI EventUI;
typedef struct EventUIParams EventUIParams;
typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void EventUI_CallState(const void *f, void *o);
void EventUI_Close(void);
void *EventUI_Ctor(EventUI *event);
void EventUI_Draw(int arg0);
void EventUI_Dtor(EventUI *event, int f);
void EventUI_Finish(EventUI *event);
int EventUI_Get(void);
int EventUI_GetFinished(EventUI *event);
int EventUI_GetReady(int arg0);
int EventUI_IsFinished(void);
void EventUI_IsMotionDone(EventUI *event);
int EventUI_IsReady(void);
void EventUI_Open(int p0, int p1);
int EventUI_PlayMotion(EventUI *event);
void EventUI_SetMotion(EventUI *event, int motion, int p2);
void EventUI_SetParam(void *state, const EventUIParams *eventUIParams);
void EventUI_SetPhase(ScreenState *screenState, int x);
void EventUI_StartClose(EventUI *event);
void EventUI_StartOpen(EventUI *event, int image, int partImage, int arg3);
int EventUI_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void EventUI_StaticInit(void);
int EventUI_Unload(EventUI *event);
int EventUI_Update(int p0);
void EventUI_UpdateClose(EventUI *event);
void EventUI_UpdateMain(void);
#ifdef __cplusplus
bool EventUI_Create(void);
bool EventUI_IsState(void *s, MethodPtr v);
void EventUI_SetState(void *s, MethodPtr v, bool b);
void EventUI_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
