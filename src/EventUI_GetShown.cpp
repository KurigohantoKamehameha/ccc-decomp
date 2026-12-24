#include "game/event_ui.h"

extern "C" {

int EventUI_GetShown(EventUI *event)
{
  unsigned char *new_var;
  new_var = (unsigned char *) ((char *)&event->params);
  return (int) (*new_var);
}

}
