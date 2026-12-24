#include "game/scroll_bar.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void ScrollBar_ScrollDown(ScrollBar *bar, s32 arg1)
{
  f32 temp_f12;
  f32 new_var;
  f32 temp_f13;
  temp_f12 = bar->current.maxOffset;
  temp_f13 = bar->current.offset + (((f32) arg1) * bar->current.step);
  bar->current.offset = temp_f13;
  new_var = temp_f13;
  if (!(new_var <= temp_f12))
  {
    bar->current.offset = temp_f12;
  }
}

}
