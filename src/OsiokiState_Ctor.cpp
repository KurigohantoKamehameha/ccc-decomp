struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int cursor; int cursorState; unsigned char ready; };
extern "C" struct PMF D_089B8B88;
extern "C" struct O *OsiokiState_Ctor(struct O *s){ s->current = D_089B8B88; s->previous = D_089B8B88; s->phase = 0; s->cursor = 0; s->cursorState = 0; s->ready = 1; return s; }
