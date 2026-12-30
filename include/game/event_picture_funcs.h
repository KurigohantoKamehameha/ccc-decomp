#ifndef GAME_EVENT_PICTURE_FUNCS_H
#define GAME_EVENT_PICTURE_FUNCS_H

typedef struct EventPicture EventPicture;

#ifdef __cplusplus
extern "C" {
#endif
void *EventPicture_Ctor(EventPicture *picture);
void EventPicture_Dtor(EventPicture *picture, int flag);
#ifdef __cplusplus
}
#endif

#endif
