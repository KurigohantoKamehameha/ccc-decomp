#include "game/event.h"

struct E { int k; int a[3]; float f10[0x15]; unsigned char f64; };

int EventRes_GetCount(void *, int); struct E *EventRes_GetPicture(void *, int); void func_088B9600(float *); void func_088B9680(float *); void func_088B9640(float *);
void Event_DrawPictures(struct Event *o){ int i; if (EventRes_GetCount(o->res, 2) > 0) { for (i = 0; i < EventRes_GetCount(o->res, 2); i++) { struct E *e = EventRes_GetPicture(o->res, i); if (e && e->k >= 0) { if (e->f64) func_088B9600(e->f10); func_088B9680(e->f10); if (e->f64) func_088B9640(e->f10); } } } }
