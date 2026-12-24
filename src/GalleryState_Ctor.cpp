struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int column; int row; int image; int motion; int option; int index; int voice; unsigned char active; unsigned char variant; };
extern "C" struct PMF D_089B6298;
extern "C" struct O *GalleryState_Ctor(struct O *s){ s->current = D_089B6298; s->previous = D_089B6298; s->phase = 0; s->column = 0; s->row = 0; s->image = 0; s->motion = 0; s->option = 0; s->index = 0; s->voice = -1; s->active = 1; s->variant = 0; return s; }
