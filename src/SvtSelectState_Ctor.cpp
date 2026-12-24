struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int cursor; unsigned char finished; };
extern "C" struct PMF D_089BA37C;
extern "C" struct O *SvtSelectState_Ctor(struct O *s){ s->current = D_089BA37C; s->previous = D_089BA37C; s->phase = 0; s->cursor = 0; s->finished = 0; return s; }
