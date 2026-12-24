#include "game/funcs.h"
struct T { char b[0x1A0]; };
extern "C" struct T *g_TimeIcon;
extern "C" void TimeIcon_Ctor(struct T *);
extern "C" bool TimeIcon_Create(void){ if (!g_TimeIcon) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x1A0); if (p) { TimeIcon_Ctor(p); r = p; } g_TimeIcon = r; } return g_TimeIcon != 0; }
