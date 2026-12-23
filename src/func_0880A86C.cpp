#include "game/actor.h"

extern "C" float func_0880A86C(struct Actor *s){ if (s->fade.state == 0) return 1.0f; if (s->fade.length == 0) return 1.0f; return (float)(s->fade.time / s->fade.length); }
