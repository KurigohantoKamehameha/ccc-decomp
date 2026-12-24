#include "game/staff_roll.h"

struct V { unsigned char v; bool f; };

extern "C" void StaffRoll_SetParam(void *, struct V *);
extern "C" void StaffRoll_Finish(struct StaffRoll *s){ struct V t; t.v = s->params.f0; t.f = true; StaffRoll_SetParam(((char *)&s->state), &t); }
