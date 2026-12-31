#ifndef GAME_EVENT_MODEL_FUNCS_H
#define GAME_EVENT_MODEL_FUNCS_H

#include "game/addr.h"

typedef struct EventModel EventModel;

#ifdef __cplusplus
extern "C" {
#endif
EventModel *EventModel_Ctor(EventModel *model, int texBank, int layoutRes, int resTable, int motion);
void EventModel_Draw(EventModel *eventModel);
void EventModel_Dtor(EventModel *eventModel, int flags);
void EventModel_FreePak(EventModel *eventModel);
int EventModel_IsDone(EventModel *eventModel);
int EventModel_IsPakReady(EventModel *eventModel);
Addr EventModel_Play(EventModel *eventModel);
void EventModel_Release(EventModel *eventModel);
void EventModel_ReleasePak(EventModel *eventModel);
void EventModel_RequestPak(EventModel *eventModel);
void EventModel_SetPath(EventModel *model, const char *path);
void EventModel_Update(EventModel *eventModel);
#ifdef __cplusplus
}
#endif

#endif
