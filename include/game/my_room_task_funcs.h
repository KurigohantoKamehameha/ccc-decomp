#ifndef GAME_MY_ROOM_TASK_FUNCS_H
#define GAME_MY_ROOM_TASK_FUNCS_H

typedef struct MyRoom MyRoom;

#ifdef __cplusplus
extern "C" {
#endif
void MyRoomTask_Dtor(MyRoom *room, int flags);
#ifdef __cplusplus
}
#endif

#endif
