#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

extern int g_HiddenRequests;
inline signed char *inline_fn(void *arg0)
{
  return (signed char *) arg0;
}

void ActorMgr_RequestHidden(int arg0, int arg1, int arg2)
{
  void *temp_s1;
  void *temp_v0;
  temp_v0 = Mem_New(0x18);
  *((int *) (((signed char *) temp_v0) + 0)) = arg0;
  *((int *) (((signed char *) temp_v0) + 4)) = arg1;
  temp_s1 = (void *) (inline_fn(temp_v0) + 0xC);
  *((int *) (((signed char *) temp_v0) + 8)) = arg2;
  DList_Init(temp_s1);
  *((void **) (((signed char *) temp_v0) + 0xC)) = temp_v0;
  DList_InsertBefore(&g_HiddenRequests, temp_s1);
}

}
