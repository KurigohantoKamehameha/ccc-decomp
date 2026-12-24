#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_HiddenRequests;
inline s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

void ActorMgr_RequestHidden(s32 arg0, s32 arg1, s32 arg2)
{
  void *temp_s1;
  void *temp_v0;
  temp_v0 = Mem_New(0x18);
  *((s32 *) (((s8 *) temp_v0) + 0)) = arg0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = arg1;
  temp_s1 = (void *) (inline_fn(temp_v0) + 0xC);
  *((s32 *) (((s8 *) temp_v0) + 8)) = arg2;
  DList_Init(temp_s1);
  *((void **) (((s8 *) temp_v0) + 0xC)) = temp_v0;
  DList_InsertAfter(&g_HiddenRequests, temp_s1);
}

}
