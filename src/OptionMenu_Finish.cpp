#include "game/option_menu.h"

struct V { unsigned char v; bool f; };

extern "C" void OptionMenu_SetParam(void *, struct V *);
extern "C" void OptionMenu_Finish(struct OptionMenu *s){ struct V t; t.v = s->params.started; t.f = true; OptionMenu_SetParam(((char *)&s->state), &t); }
