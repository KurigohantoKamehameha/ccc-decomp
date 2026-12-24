#include "game/event_ui.h"

extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
s32 EventUI_GetShown(EventUI *event)
{
  u8 *new_var;
  new_var = (u8 *) ((char *)&event->params);
  return (s32) (*new_var);
}

}
