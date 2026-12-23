#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

typedef int s32;
typedef signed char s8;
extern s32 g_LayoutHidden;
void SkillIcon_PlayIn(void *arg0)
{
  s32 temp_a1;
  s8 *new_var2;
  s32 new_var;
  void *temp_s0;
  temp_a1 = *((s32 *) (((s8 *) arg0) - -0x58));
  new_var = temp_a1;
  if (new_var != 9)
  {
    new_var2 = (s8 *) arg0;
    ;
    if (new_var != 0xB)
    {
      Layout_ClearFlags((void *) (new_var2 + 0x50), g_LayoutHidden);
      Layout_PlayMotion((void *) (new_var2 + 0x50), 9, 1, 0);
    }
  }
}

}
