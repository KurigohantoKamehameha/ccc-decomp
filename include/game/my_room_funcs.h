#ifndef GAME_MY_ROOM_FUNCS_H
#define GAME_MY_ROOM_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Menu Menu;
typedef struct MyRoomView MyRoomView;
typedef struct MyRoom MyRoom;
typedef struct MyRoomParam MyRoomParam;

#ifdef __cplusplus
extern "C" {
#endif
void MyRoom_BackToTop(MyRoom *myRoom);
void MyRoom_BuildItems3(MyRoom *myRoom);
void MyRoom_BuildItemsFemale(MyRoom *myRoom);
void MyRoom_BuildItemsMale(MyRoom *myRoom);
void MyRoom_BuildPlayerCostumes(MyRoom *myRoom);
void MyRoom_BuildServantCostumes(MyRoom *myRoom);
void MyRoom_BuildTopItems(MyRoom *myRoom);
void MyRoom_CallState(const void *f, void *o);
void MyRoom_CheckMotionStop(MyRoom *room);
void MyRoom_ClearChanged(MyRoom *myRoom);
void MyRoom_Close(void);
void MyRoom_CommitParam(MyRoom *myRoom);
int MyRoom_CountCostumes(int mode);
int MyRoom_CountExtraItems(int mode);
int MyRoom_CountOwnedCostumes(int mode);
Menu *MyRoom_Ctor(MyRoom *myRoom);
void MyRoom_Detach(void);
void MyRoom_Draw(MyRoomView *o);
void MyRoom_DrawPage0(MyRoom *myRoom);
void MyRoom_DrawPage1(MyRoom *myRoom);
void MyRoom_DrawPage10(MyRoom *myRoom);
void MyRoom_DrawPage2(MyRoom *myRoom);
void MyRoom_DrawPage3(MyRoom *myRoom);
void MyRoom_DrawPage4(MyRoom *myRoom);
void MyRoom_DrawPage5(MyRoom *myRoom);
void MyRoom_DrawPage7(MyRoom *myRoom);
void MyRoom_DrawPage9(MyRoom *myRoom);
void MyRoom_FreeTexBank(MyRoom *myRoom);
int MyRoom_Get(void);
int MyRoom_GetItemCount(MyRoom *myRoom);
int MyRoom_GetResult(MyRoom *myRoom);
int MyRoom_HasAccessory(MyRoom *myRoom);
int MyRoom_HasFlag4A(MyRoom *myRoom);
int MyRoom_HasFlag4B(MyRoom *myRoom);
int MyRoom_HasFlag7D(MyRoom *myRoom);
int MyRoom_HasOtherCostume(MyRoom *myRoom);
void MyRoom_HighlightPart(MyRoom *myRoom, const char *name, unsigned char both);
void MyRoom_InitGlobal(void);
unsigned char MyRoom_IsChanged(MyRoom *myRoom);
int MyRoom_IsClosed(void);
int MyRoom_IsPlayerCostume(MyRoom *myRoom, int x);
int MyRoom_IsPlayerItem(MyRoom *myRoom, int x);
int MyRoom_IsReady(void);
int MyRoom_IsServantCostume(MyRoom *myRoom, int x);
int MyRoom_LoadAssets(MyRoom *myRoom);
void MyRoom_LoadAssets2(MyRoom *myRoom);
void MyRoom_OpenCostumePage(MyRoom *myRoom);
void MyRoom_OpenPage1(MyRoom *myRoom);
void MyRoom_OpenPage1Alt(MyRoom *myRoom);
void MyRoom_OpenPage2(MyRoom *myRoom);
void MyRoom_OpenPage4(MyRoom *myRoom);
void MyRoom_OpenPage5(MyRoom *myRoom);
void MyRoom_PlayMotion(MyRoom *myRoom, int id, bool rev, bool loop);
void MyRoom_ReturnToPage4(MyRoom *myRoom);
void MyRoom_ReturnToPage4Alt(MyRoom *myRoom);
void MyRoom_SetIconVisible(MyRoom *myRoom, unsigned char x);
void MyRoom_SetParam(void *o, const MyRoomParam *myRoomParam);
void MyRoom_SetPhase(MyRoom *myRoom, int x);
void MyRoom_SetViewerActive(MyRoom *myRoom, unsigned char on);
void MyRoom_StartClose(int p0);
void MyRoom_StartOpen(MyRoom *myRoom);
void MyRoom_Unload(MyRoom *myRoom);
void MyRoom_UnloadTrap(void);
void MyRoom_Update(MyRoom *myRoom);
#ifdef __cplusplus
bool MyRoom_IsState(ScreenState *state, ScreenStateFunc method);
bool MyRoom_Open(void);
void MyRoom_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void MyRoom_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool MyRoom_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
