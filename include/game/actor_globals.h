#ifndef GAME_ACTOR_GLOBALS_H
#define GAME_ACTOR_GLOBALS_H

#include "game/hidden_request.h"

#ifdef __cplusplus
extern "C" {
#endif
extern HiddenRequestLink g_HiddenRequests;
extern int g_StickSteerFlags;
extern float g_StickSteerYaw;
extern char Actor_vtable[];
#ifdef __cplusplus
}
#endif

#endif
