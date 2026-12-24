#include "game/funcs.h"
struct T { char b[0xE0]; };
extern "C" struct T *g_EventUI;
extern "C" void EventUI_Ctor(struct T *);
extern "C" bool EventUI_Create(void){ if (!g_EventUI) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xE0); if (p) { EventUI_Ctor(p); r = p; } g_EventUI = r; } return g_EventUI != 0; }
