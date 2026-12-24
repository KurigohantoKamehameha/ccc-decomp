#include "game/funcs.h"
#include "game/layout.h"
#include "game/gallery_screen.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int Gallery_LoadPack_method;
extern int g_TaskList;
extern int Gallery_vtable;
undefined4 * FileBuf_Ctor(undefined4 *param_1);
undefined4 GalleryTexList_Ctor(undefined4 param_1);
undefined4 Layout_Ctor(Layout *param_1);
void LoadScreen_SetMode(int param_1);
undefined4 * Layout_Init(Layout *param_1);
undefined4 * Surface_Ctor(undefined4 *param_1);
void Task_SetPriority(int param_1,int param_2);
undefined4 * GalleryState_Ctor(undefined4 *param_1);
void Gallery_SetState(undefined4 param_1,undefined4 *param_2,undefined1 param_3);

int Gallery_Ctor(GalleryScreen *screen)
{
  List_Init(screen,0);
  screen->vtable = &Gallery_vtable;
  Layout_Init((Layout *)((char *)&screen->layout));
  Surface_Ctor((char *)&screen->image);
  GalleryState_Ctor((char *)&screen->state);
  Layout_Ctor((Layout *)((char *)&screen->indicator));
  screen->f1A0 = 0;
  GalleryTexList_Ctor((char *)screen->textures);
  FileBuf_Ctor((char *)&screen->text);
  screen->voiceId = 0xffffffff;
  screen->delay = 0;
  List_PushBack(g_TaskList,screen);
  Task_SetPriority(screen,7);
  Gallery_SetState( (char *)&screen->state,&Gallery_LoadPack_method,0);
  LoadScreen_SetMode(1);
  return screen;
}
