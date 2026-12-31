#ifndef GAME_AREA_ROUTE_GLOBALS_H
#define GAME_AREA_ROUTE_GLOBALS_H

#include "game/ref.h"

typedef struct AreaRoute AreaRoute;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(AreaRoute) g_AreaRoute;
extern char AreaRoute_vtable[];
#ifdef __cplusplus
}
#endif

#endif
