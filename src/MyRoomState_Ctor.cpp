struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int cursor; int nextCursor; int glassColumn; int glassRow; int legColumn; int legRow; unsigned char finished; };
extern "C" struct PMF D_089BD0B8;
extern "C" struct O *MyRoomState_Ctor(struct O *s){ s->current = D_089BD0B8; s->previous = D_089BD0B8; s->phase = 0; s->cursor = 0; s->nextCursor = 0; s->glassColumn = 0; s->glassRow = 0; s->legColumn = 0; s->legRow = 0; s->finished = 0; return s; }
