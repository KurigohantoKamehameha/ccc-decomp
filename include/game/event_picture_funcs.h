#ifndef GAME_EVENT_PICTURE_FUNCS_H
#define GAME_EVENT_PICTURE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *EventPicture_Ctor(void *memory);
void EventPicture_Dtor(EventPicture *picture, int flag);
#ifdef __cplusplus
}
#endif

#endif
