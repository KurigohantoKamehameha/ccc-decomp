#include "game/scroll_bar.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void ScrollBar_ScrollDown(ScrollBar *arg0, s32 arg1)
{
  f32 temp_f12;
  f32 new_var;
  f32 temp_f13;
  temp_f12 = arg0->current.maxOffset;
  temp_f13 = arg0->current.offset + (((f32) arg1) * arg0->current.step);
  arg0->current.offset = temp_f13;
  new_var = temp_f13;
  if (!(new_var <= temp_f12))
  {
    arg0->current.offset = temp_f12;
  }
}

}
