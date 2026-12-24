#ifndef GAME_EVENT_PAK_FUNCS_H
#define GAME_EVENT_PAK_FUNCS_H

typedef struct EventHandle EventHandle;

#ifdef __cplusplus
extern "C" {
#endif
EventHandle *EventPak_Ctor(EventHandle *eventHandle);
#ifdef __cplusplus
}
#endif

#endif
