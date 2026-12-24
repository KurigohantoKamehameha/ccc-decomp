#include "game/screen_state.h"
#include "game/event_ui.h"
#include "game/event_ui_funcs.h"

extern "C" {
typedef struct B2 {
    unsigned char a, b;
} B2;

extern const ScreenStateFunc EventUI_UpdateLoading_method;

void EventUI_StartOpen(EventUI *event, int image, int partImage, int arg3)
{
    B2 t;
    event->image = image;
    if (event->image < 0)
        event->image = 0;
    event->partImage = partImage;
    t.a = 0;
    t.b = 0;
    EventUI_SetParam(((char *)&event->state), (const EventUIParams *)&t);
    EventUI_SetState(&event->state, EventUI_UpdateLoading_method, 0);
}
}
