#include "game/event_ui.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
s32 EventUI_GetShown(EventUI *arg0)
{
  u8 *new_var;
  new_var = (u8 *) ((char *)&arg0->params);
  return (s32) (*new_var);
}

}
