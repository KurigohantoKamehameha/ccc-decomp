#ifndef GAME_MY_ROOM_GLOBALS_H
#define GAME_MY_ROOM_GLOBALS_H

#include "game/ref.h"
#include "game/asset_buffer.h"
#include "game/my_room_param.h"
#include "game/screen_state.h"

typedef struct MyRoom MyRoom;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(MyRoom) g_MyRoom;
extern AssetBuffer g_MyRoomPos;
extern ScreenStateFunc MyRoom_UpdateOpen_method;
extern ScreenStateFunc MyRoom_Unload_method;
extern MyRoomPartNames g_MyRoomRows[6];
extern const char D_089BD0A8[];
extern const char D_089BD0B0[];
extern const char D_089BD0C8[];
extern REF(const char) g_MyRoomFontParts[6];
#ifdef __cplusplus
}
#endif

#endif
