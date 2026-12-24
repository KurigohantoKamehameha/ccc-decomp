#ifndef GAME_MY_ROOM_GLOBALS_H
#define GAME_MY_ROOM_GLOBALS_H

#include "game/asset_buffer.h"
#include "game/my_room_param.h"
#include "game/screen_state.h"

typedef struct MyRoom MyRoom;

#ifdef __cplusplus
extern "C" {
#endif
extern MyRoom *g_MyRoom;
extern AssetBuffer g_MyRoomPos;
extern ScreenStateFunc D_089BCD98;
extern ScreenStateFunc D_089BCDB8;
extern MyRoomPartNames D_089BCF78[6];
extern const char D_089BD0A8[];
extern const char D_089BD0B0[];
extern const char D_089BD0C8[];
extern const char *D_08A295A0[6];
#ifdef __cplusplus
}
#endif

#endif
