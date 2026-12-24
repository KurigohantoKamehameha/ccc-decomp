#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
extern "C" {

typedef int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef s32 M2C_UNK;
int Layout_HasFlags(void *, int);
M2C_UNK Layout_Update(void *);
extern s32 g_SurfaceHidden;
extern s32 g_LayoutHidden;
void TimeIcon_Update(void *arg0)
{
  u32 var_a0;
  void *temp_s2;
  temp_s2 = (void *) (((s8 *) arg0) + 0x50);
  if (Layout_HasFlags(temp_s2, g_LayoutHidden) == 0)
  {
    if (((((Layout *) (((s8 *) arg0) + 0x50))->motion) == 0xD) && (Layout_IsMotionStop(temp_s2) != 0))
    {
      Layout_SetFlags(temp_s2, g_LayoutHidden);
      var_a0 = 0;
      arg0 = (void *) (((s8 *) arg0) + 0xB0);
      do
      {
        var_a0 += 1;
        *((s32 *) (((s8 *) arg0) + 0x34)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x34))) | g_SurfaceHidden);
        arg0 = (void *) (((s8 *) arg0) + 0x50);
      }
      while (var_a0 < 3U);
    }
    Layout_Update(temp_s2);
  }
}

}
