#ifndef GAME_EVENT_MODEL_FUNCS_H
#define GAME_EVENT_MODEL_FUNCS_H

typedef struct EventModel EventModel;

#ifdef __cplusplus
extern "C" {
#endif
int EventModel_Ctor(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
void EventModel_Draw(EventModel *eventModel);
void EventModel_Dtor(EventModel *eventModel, int f);
int EventModel_FreePak(EventModel *eventModel);
int EventModel_IsDone(EventModel *eventModel);
int EventModel_IsPakReady(EventModel *eventModel, int b, int c, int d);
int EventModel_Play(EventModel *eventModel);
void EventModel_Release(EventModel *eventModel);
int EventModel_ReleasePak(EventModel *eventModel);
void EventModel_RequestPak(EventModel *eventModel);
void EventModel_SetPath(void *arg0, int arg1);
void EventModel_Update(EventModel *eventModel);
#ifdef __cplusplus
}
#endif

#endif
