#include "game/event_res.h"


void EventRes_AddPak(struct EventRes *o, int a, int b){ int i; int n = o->handleCount; if (n < 15) { for (i = 0; i < 15; i++) { if (o->handles[i].handle == 0) { o->handles[i].handle = a; o->handles[i].id = b; o->handleCount = n + 1; break; } } } }
