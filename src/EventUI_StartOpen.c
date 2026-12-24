#include "game/event_ui.h"

typedef struct B2 { unsigned char a, b; } B2;

extern char EventUI_UpdateLoading_method[1];
void EventUI_SetParam(void *, B2 *);
void EventUI_SetState(void *, void *, int);
void EventUI_StartOpen(EventUI *o, int a, int b)
{
    B2 t;
    o->image = a; if (o->image < 0) o->image = 0;
    o->partImage = b;
    t.a = 0;
    t.b = 0;
    EventUI_SetParam(((char *)&o->state), &t);
    EventUI_SetState(((char *)&o->state), EventUI_UpdateLoading_method, 0);
}
